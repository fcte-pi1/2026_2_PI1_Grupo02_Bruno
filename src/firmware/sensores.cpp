#include "sensores.h"

int16_t FRONTAL = 0;
int16_t ESQUERDO = 0;
int16_t DIREITO = 0;
int16_t TRASEIRO = 0;

namespace {
constexpr int FRONTAL_TH = 2200;
constexpr int LATERAL_TH = 3000;
constexpr int TRASEIRO_TH = 1500;
constexpr int CENTRO_LATERAL = 45;
constexpr int HISTERESE = 100;
constexpr uint8_t AMOSTRAS_TRANSICAO = 3;
constexpr int LIMITE_PISO_ADC = 8;
constexpr uint8_t AMOSTRAS_PISO = 8;

struct SensorParede {
  bool parede = false;
  uint8_t transicao = 0;

  bool atualizar(int leitura, int limiar, bool paradaImediata = false) {
    bool detectada = leitura < limiar + (parede ? HISTERESE : 0);
    if (detectada == parede) {
      transicao = 0;
    } else if (++transicao >= AMOSTRAS_TRANSICAO || (detectada && paradaImediata)) {
      parede = detectada;
      transicao = 0;
    }
    return parede;
  }
};

SensorParede frontal, traseiro, esquerdo, direito;
uint8_t amostrasNoPiso = 0;

int16_t lerMediana(int pino) {
  int a = analogRead(pino);
  int b = analogRead(pino);
  int c = analogRead(pino);
  return max(min(a, b), min(max(a, b), c));
}

int comprimirLeituraLateral(int leitura) {
  // Preserva a faixa medida perto do centro e mantém informação acima do antigo corte em 100.
  return leitura <= 100 ? leitura : 100 + (leitura - 100) / 20;
}
} // namespace

uint8_t getSensoresParede() {
  FRONTAL = lerMediana(FRONTAL_RECEPTOR);
  TRASEIRO = lerMediana(TRASEIRO_RECEPTOR);
  ESQUERDO = lerMediana(ESQUERDO_RECEPTOR);
  DIREITO = lerMediana(DIREITO_RECEPTOR);

  // Uma parede próxima pode zerar um canal. A suspeita requer os quatro canais juntos.
  if (max(max(FRONTAL, TRASEIRO), max(ESQUERDO, DIREITO)) <= LIMITE_PISO_ADC) {
    if (amostrasNoPiso < AMOSTRAS_PISO) ++amostrasNoPiso;
  } else {
    amostrasNoPiso = 0;
  }

  uint8_t paredes = 0;
  if (frontal.atualizar(FRONTAL, FRONTAL_TH, true)) paredes |= PAREDE_FRENTE;
  if (traseiro.atualizar(TRASEIRO, TRASEIRO_TH)) paredes |= PAREDE_TRASEIRA;
  if (esquerdo.atualizar(ESQUERDO, LATERAL_TH)) paredes |= PAREDE_ESQUERDA;
  if (direito.atualizar(DIREITO, LATERAL_TH)) paredes |= PAREDE_DIREITA;
  return paredes;
}

bool sensoresNoPisoADC() {
  return amostrasNoPiso > 0;
}

bool sensoresPossivelmenteSaturados() {
  return amostrasNoPiso >= AMOSTRAS_PISO;
}

bool getErroSensores(uint8_t paredes, int16_t& erro) {
  bool temEsq = paredes & PAREDE_ESQUERDA;
  bool temDir = paredes & PAREDE_DIREITA;
  if ((!temEsq && !temDir) || (temEsq && temDir &&
      ESQUERDO <= LIMITE_PISO_ADC && DIREITO <= LIMITE_PISO_ADC)) {
    return false;
  }

  int esq = temEsq ? comprimirLeituraLateral(ESQUERDO) : CENTRO_LATERAL;
  int dir = temDir ? comprimirLeituraLateral(DIREITO) : CENTRO_LATERAL;
  // Erro positivo pede uma correção para a esquerda.
  erro = esq - dir;
  if (abs(erro) < 2) erro = 0;
  return true;
}
