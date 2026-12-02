#include "controlador.h"
#include "motores.h"
#include "odometria.h"
#include "sensores.h"
#include "wifi_controle.h"

#include <array>
#include <cassert>
#include <cmath>
#include <cstdio>

void setup();
void loop();

namespace {
unsigned long tempo = 0;
unsigned long paradaRemotaEm = 0;
std::array<int, 40> adc{};
int ruidoFrontal = -1;
int pwmE = 0, pwmD = 0;
int primeiraPotenciaE = 0, primeiraPotenciaD = 0;
int girosE = 0, girosD = 0;
int resGerais = 0;
int interrupcoes = 0, conclusoes = 0;
bool frenteTravada = false;
bool rodaDTravada = false;
bool girarNoLugarNaRe = false;

void sensores(int frente, int tras, int esquerda, int direita) {
  adc[FRONTAL_RECEPTOR] = frente;
  adc[TRASEIRO_RECEPTOR] = tras;
  adc[ESQUERDO_RECEPTOR] = esquerda;
  adc[DIREITO_RECEPTOR] = direita;
}

void amostrar(int vezes) {
  for (int i = 0; i < vezes; ++i) {
    delay(TS);
    atualizarEntradasControle();
  }
}

void iniciar(int rows = 4, int cols = 4, StartPosition pos = START_BOTTOM_LEFT, bool telemetria = false) {
  estadoControle = EstadoControle::Parado;
  sensores(3600, 3600, 2500, 2500);
  amostrar(10);
  odometriaConfigurarExecucao(rows, cols, pos, telemetria);
  resetControlador();
  paradaRemotaEm = 0;
  primeiraPotenciaE = primeiraPotenciaD = 0;
  girosE = girosD = resGerais = interrupcoes = conclusoes = 0;
  frenteTravada = rodaDTravada = girarNoLugarNaRe = false;
  estadoControle = EstadoControle::Rodando;
}
void verificarPose(int linha, int coluna, Heading orientacao) {
  OdometriaSnapshot pose = odometriaObterSnapshot();
  assert(pose.row == linha && pose.col == coluna && pose.heading == orientacao);
}
} // namespace

void pinMode(int, int) {}
void digitalWrite(int, int) {}
int digitalRead(int) { return HIGH; }
int analogRead(int pino) {
  if (pino == FRONTAL_RECEPTOR && ruidoFrontal >= 0) {
    int amostra = ruidoFrontal;
    ruidoFrontal = -1;
    return amostra;
  }
  return adc[pino];
}
unsigned long millis() { return tempo; }
void delay(unsigned long ms) {
  if (!(frenteTravada && pwmE > 0)) {
    encoder_esquerda.pulsos -= pwmE * static_cast<int64_t>(ms) / 100;
  }
  if (!rodaDTravada && !(frenteTravada && pwmD > 0)) {
    int direcao = girarNoLugarNaRe && pwmE < 0 && pwmD < 0 ? -1 : 1;
    encoder_direita.pulsos -= direcao * pwmD * static_cast<int64_t>(ms) / 100;
  }
  tempo += ms;
  if (paradaRemotaEm && tempo >= paradaRemotaEm) {
    estadoControle = EstadoControle::Parando;
    paradaRemotaEm = 0;
  }
}

void initMotores() { pararMotores(); }
void pararMotores() { pwmE = pwmD = 0; }
void setMotores(int16_t esq, int16_t dir) {
  if (esq > 0 && dir == 0 && pwmE == 0) ++girosE;
  if (dir > 0 && esq == 0 && pwmD == 0) ++girosD;
  if (esq < 0 && dir < 0 && pwmE == 0 && pwmD == 0) ++resGerais;
  if (esq > 0 && dir > 0 && primeiraPotenciaE == 0) {
    primeiraPotenciaE = esq;
    primeiraPotenciaD = dir;
  }
  pwmE = esq;
  pwmD = dir;
}

void initComunicacao() {}
bool mqttExecucaoAtiva() { return false; }
bool mqttConsumirInicioRemoto() { return false; }
void mqttNotificarConclusao(bool sucesso) { conclusoes += sucesso; }
void mqttNotificarInterrupcaoLocal() { ++interrupcoes; }
DadosEletricos obterDadosEletricos() { return {}; }

int main() {
  setup();

  iniciar();
  ruidoFrontal = 0;
  amostrar(1);
  assert(!(paredes & PAREDE_FRENTE));
  sensores(2199, 3600, 2500, 2500);
  amostrar(1);
  assert(paredes & PAREDE_FRENTE);
  sensores(2250, 3600, 2500, 3200);
  amostrar(2);
  assert((paredes & PAREDE_FRENTE) && (paredes & PAREDE_DIREITA));
  amostrar(1);
  assert((paredes & PAREDE_FRENTE) && !(paredes & PAREDE_DIREITA));
  sensores(2400, 3600, 2500, 3200);
  amostrar(3);
  assert(!(paredes & PAREDE_FRENTE));
  sensores(0, 0, 0, 0);
  amostrar(7);
  assert(controleRodando());
  amostrar(1);
  assert(!controleRodando() && interrupcoes == 1);

  iniciar();
  odometriaIniciarTranslacao();
  odometriaAtualizarTranslacao(20);
  odometriaIniciarTranslacao();
  odometriaAtualizarTranslacao(15);
  assert(odometriaObterSnapshot().col == 0);
  odometriaAtualizarTranslacao(16);
  assert(odometriaObterSnapshot().col == 1);
  odometriaAtualizarTranslacao(14);
  assert(odometriaObterSnapshot().col == 0);
  assert(std::abs(odometriaObterSnapshot().distanceMeters - 38 * 0.165f / 72) < 0.00001f);

  for (int recuo : {0, 45}) {
    iniciar(4, 6, START_BOTTOM_RIGHT);
    odometriaIniciarTranslacao();
    odometriaAtualizarTranslacao(3 * PASSO_CELULA_ENCODER);
    odometriaAplicarGiro(-90);
    odometriaIniciarTranslacao();
    odometriaAtualizarTranslacao(-recuo);
    odometriaIniciarTranslacao();
    odometriaAtualizarTranslacao(recuo == 0 ? 5 : 28);
    verificarPose(3, 2, HEADING_NORTH);

    odometriaAplicarGiro(-90);
    verificarPose(2, 2, HEADING_EAST);
    odometriaIniciarTranslacao();
    odometriaAtualizarTranslacao(PASSO_CELULA_ENCODER);
    verificarPose(2, 3, HEADING_EAST);
    odometriaAtualizarTranslacao(2 * PASSO_CELULA_ENCODER);
    verificarPose(2, 4, HEADING_EAST);
  }

  iniciar(4, 4, START_BOTTOM_RIGHT);
  odometriaIniciarTranslacao();
  odometriaAtualizarTranslacao(30);
  odometriaAplicarGiro(180);
  odometriaIniciarTranslacao();
  odometriaAtualizarTranslacao(-7);
  verificarPose(3, 2, HEADING_EAST);

  OdometriaSnapshot amostra;
  for (int recuo : {13, 21}) {
    iniciar(5, 6, START_BOTTOM_RIGHT, true);
    odometriaIniciarTranslacao();
    odometriaAtualizarTranslacao(2 * PASSO_CELULA_ENCODER + 17);
    odometriaAplicarGiro(-90);
    odometriaIniciarTranslacao();
    odometriaAtualizarTranslacao(-recuo);
    verificarPose(4, 2, HEADING_NORTH);
    odometriaAplicarGiro(-90);
    verificarPose(3, 3, HEADING_EAST);

    bool saiPrimeiro = recuo == 21;
    const std::array<std::array<int, 3>, 7> trajeto {{
      {4, 5, HEADING_WEST},
      {4, 4, HEADING_WEST},
      {4, 3, HEADING_WEST},
      {4, 2, HEADING_WEST},
      {4, 2, HEADING_NORTH},
      {saiPrimeiro ? 4 : 3, saiPrimeiro ? 3 : 2, HEADING_NORTH},
      {3, 3, HEADING_EAST}
    }};
    for (auto [linha, coluna, orientacao] : trajeto) {
      for (int tentativa = 0; tentativa < 2; ++tentativa) {
        assert(odometriaObterAmostraTelemetria(amostra));
        assert(amostra.row == linha && amostra.col == coluna && amostra.heading == orientacao);
      }
      odometriaConfirmarTransicao();
    }
    assert(!odometriaObterAmostraTelemetria(amostra));
  }

  iniciar(4, 4, START_BOTTOM_LEFT, true);
  for (int i = 0; i < 300; ++i) {
    odometriaAplicarGiro(180);
    assert(odometriaObterAmostraTelemetria(amostra));
    assert(amostra.heading == (i % 2 == 0 ? HEADING_EAST : HEADING_WEST));
    odometriaConfirmarTransicao();
  }
  assert(odometriaObterAmostraTelemetria(amostra) && amostra.heading == HEADING_EAST);
  odometriaConfirmarTransicao();
  for (int i = 0; i < 128 && !odometriaFilaNoLimite(); ++i) odometriaAplicarGiro(180);
  assert(odometriaFilaNoLimite());
  amostrar(1);
  assert(!controleRodando() && interrupcoes == 1 && pwmE == 0 && pwmD == 0);
  assert(odometriaObterAmostraTelemetria(amostra));

  iniciar(1, 2);
  sensores(3600, 3600, 60, 30);
  amostrar(3);
  loop();
  assert(pwmE == 0 && pwmD == 0);
  assert(primeiraPotenciaE < primeiraPotenciaD);
  assert(odometriaObterSnapshot().col == 1);
  loop();
  assert(conclusoes == 1 && !controleRodando());
  loop();
  assert(conclusoes == 1);

  iniciar(4, 4, START_BOTTOM_RIGHT);
  curva(-90, false);
  OdometriaSnapshot pose = odometriaObterSnapshot();
  assert(girosE == 1 && girosD == 0 && pose.heading == HEADING_NORTH);
  assert(pose.row == 2 && pose.col == 3);

  iniciar(4, 6, START_BOTTOM_RIGHT);
  odometriaIniciarTranslacao();
  odometriaAtualizarTranslacao(3 * PASSO_CELULA_ENCODER);
  sensores(3600, 500, 2500, 3600);
  amostrar(3);
  curva(-90, true);
  assert(resGerais == 1 && primeiraPotenciaE > 0 && primeiraPotenciaD > 0);
  verificarPose(3, 2, HEADING_NORTH);
  curva(-90, false);
  verificarPose(2, 2, HEADING_EAST);

  iniciar(4, 4, START_BOTTOM_RIGHT);
  girarNoLugarNaRe = true;
  sensores(1500, 500, 2500, 3600);
  amostrar(3);
  curva(-90, true);
  assert(resGerais == 1 && controleRodando());
  assert(odometriaObterSnapshot().distanceMeters == 0.0f);
  verificarPose(3, 3, HEADING_NORTH);

  iniciar();
  frenteTravada = true;
  curva(-90, false);
  assert(!controleRodando() && interrupcoes == 1 && resGerais == 0);
  assert(odometriaObterSnapshot().heading == HEADING_EAST);

  iniciar();
  rodaDTravada = true;
  giro180();
  assert(!controleRodando() && interrupcoes == 1);
  assert(odometriaObterSnapshot().heading == HEADING_EAST);

  iniciar();
  frenteTravada = true;
  FRENTE_ATE_EVENTO();
  assert(controleRodando() && resGerais == 1 && pwmE == 0 && pwmD == 0);
  FRENTE_ATE_EVENTO();
  assert(!controleRodando() && resGerais == 1 && interrupcoes == 1);

  iniciar();
  frenteTravada = true;
  sensores(3600, 500, 2500, 2500);
  amostrar(3);
  FRENTE_ATE_EVENTO();
  assert(!controleRodando() && resGerais == 0 && interrupcoes == 1);

  iniciar();
  paradaRemotaEm = tempo + 50;
  FRENTE_ATE_EVENTO();
  assert(!controleRodando() && pwmE == 0 && pwmD == 0 && resGerais == 0);
  assert(interrupcoes == 0);

  iniciar();
  sensores(1500, 3600, 1500, 3600);
  amostrar(3);
  for (int i = 0; i < 13 && controleRodando(); ++i) loop();
  assert(!controleRodando() && interrupcoes == 1);
  assert(girosE == 12 && pwmE == 0 && pwmD == 0);

  std::puts("Cenarios de regressao do firmware passaram.");
}
