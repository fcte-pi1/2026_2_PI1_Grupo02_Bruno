#include "controlador.h"
#include "config_mqtt.h"
#include "motores.h"
#include "odometria.h"
#include "sensores.h"
#include "wifi_controle.h"
#include <string.h>

constexpr int PINO_BOOT = 0;
constexpr int PINO_LED_AZUL = 2;
constexpr unsigned long TEMPO_LARGADA_MS = 1500;
constexpr uint8_t MAX_VISITAS_MESMA_POSE = 3;

std::atomic<EstadoControle> estadoControle{EstadoControle::Parado};
uint8_t paredes = 0;
static bool aguardandoLargadaLocal = false;
static uint8_t visitasGiro[MAZE_MAX_DIM][MAZE_MAX_DIM][4];

static bool pararControle() {
  EstadoControle esperado = EstadoControle::Rodando;
  bool parou = estadoControle.compare_exchange_strong(esperado, EstadoControle::Parando);
  pararMotores();
  odometriaRegistrarParadaMovimento();
  return parou;
}

void pararPorFalha(const char* motivo) {
  if (!pararControle()) return;
  digitalWrite(PINO_LED_AZUL, HIGH);
  mqttNotificarInterrupcaoLocal();
  Serial.printf("[PARADA] %s. Reposicione o robo para uma nova largada.\n", motivo);
}

static void checarBotaoBoot() {
  static uint8_t amostrasPressionado = 0;
  if (digitalRead(PINO_BOOT) != LOW) {
    amostrasPressionado = 0;
    return;
  }

  if (amostrasPressionado >= 15 || ++amostrasPressionado < 15) return;
  if (controleRodando()) {
    if (pararControle()) mqttNotificarInterrupcaoLocal();
  } else if (!mqttExecucaoAtiva()) {
    EstadoControle esperado = EstadoControle::Parado;
    aguardandoLargadaLocal = estadoControle.compare_exchange_strong(esperado, EstadoControle::Rodando);
  }
}

void atualizarEntradasControle() {
  static unsigned long ultimaAmostra = millis() - TS;
  unsigned long agora = millis();
  if (agora - ultimaAmostra < TS) return;
  ultimaAmostra = agora;

  paredes = getSensoresParede();
  checarBotaoBoot();
  if (controleRodando() && !aguardandoLargadaLocal) {
    if (sensoresPossivelmenteSaturados()) {
      pararPorFalha("quatro sensores IR no piso do ADC; confira iluminacao e alimentacao");
    } else if (odometriaFilaNoLimite()) {
      pararPorFalha("fila de telemetria no limite; confira a conexao MQTT");
    }
  }
}

void aguardarControle(unsigned long duracaoMs) {
  unsigned long inicio = millis();
  while (controleRodando() && millis() - inicio < duracaoMs) {
    delay(TS);
    atualizarEntradasControle();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PINO_BOOT, INPUT_PULLUP);
  pinMode(PINO_LED_AZUL, OUTPUT);
  pinMode(FRONTAL_RECEPTOR, INPUT);
  pinMode(TRASEIRO_RECEPTOR, INPUT);
  pinMode(DIREITO_RECEPTOR, INPUT);
  pinMode(ESQUERDO_RECEPTOR, INPUT);

  initMotores();
  ESP32Encoder::useInternalWeakPullResistors = puType::up;
  encoder_esquerda.attachHalfQuad(C1_ENC_E, C2_ENC_E);
  encoder_direita.attachHalfQuad(C1_ENC_D, C2_ENC_D);
  initComunicacao();
  Serial.println("Rato Cego pronto. Inicie pelo MQTT ou pelo botao BOOT.");
}

static void iniciarNavegacao() {
  resetControlador();
  memset(visitasGiro, 0, sizeof(visitasGiro));
  digitalWrite(PINO_LED_AZUL, LOW);
  if (!sensoresPossivelmenteSaturados()) odometriaAjustarOrientacaoLargada(paredes);
}

void loop() {
  atualizarEntradasControle();
  if (estadoControle == EstadoControle::Parando) {
    pararMotores();
    odometriaRegistrarParadaMovimento();
    aguardandoLargadaLocal = false;
    estadoControle = EstadoControle::Parado;
  }

  if (mqttConsumirInicioRemoto()) iniciarNavegacao();

  if (aguardandoLargadaLocal) {
    if (digitalRead(PINO_BOOT) == LOW) {
      delay(TS);
      return;
    }

    aguardarControle(TEMPO_LARGADA_MS);
    aguardandoLargadaLocal = false;
    if (controleRodando()) {
      OdometriaSnapshot pose = odometriaObterSnapshot();
      odometriaConfigurarExecucao(pose.mazeRows, pose.mazeCols, pose.startPos);
      iniciarNavegacao();
    }
  }

  if (!controleRodando()) {
    static unsigned long ultimoPrint = 0;
    if (millis() - ultimoPrint >= 600) {
      ultimoPrint = millis();
      DadosEletricos energia = obterDadosEletricos();
      Serial.printf("[PAUSADO] IR F:%d T:%d E:%d D:%d, paredes: %02x, saturacao: %d, INA219: %s %.2f V\n",
                    FRONTAL, TRASEIRO, ESQUERDO, DIREITO, (unsigned)paredes,
                    sensoresPossivelmenteSaturados(), energia.disponivel ? "OK" : "ESTIMADO", energia.tensaoVolts);
    }
    delay(TS);
    return;
  }

  if (sensoresNoPisoADC()) {
    delay(TS);
    return;
  }

  OdometriaSnapshot pose = odometriaObterSnapshot();
  if (pose.goalReached) {
    if (pararControle()) mqttNotificarConclusao(true);
    return;
  }

  bool frente = paredes & PAREDE_FRENTE;
  bool direita = paredes & PAREDE_DIREITA;
  bool esquerda = paredes & PAREDE_ESQUERDA;

  if (!frente && direita) {
    FRENTE_ATE_EVENTO();
  } else {
    uint8_t& visitas = visitasGiro[pose.row][pose.col][pose.heading];
    if (visitas >= MAX_VISITAS_MESMA_POSE) {
      pararPorFalha("decisao de giro repetida na mesma celula e orientacao estimadas");
    } else {
      ++visitas;
      if (!direita) curva(-90, frente && esquerda);
      else if (!esquerda) curva(90, true);
      else giro180();
    }
  }
}
