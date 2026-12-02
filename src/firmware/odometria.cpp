#include "odometria.h"
#include "config_mqtt.h"
#include "controlador.h"

#include "sensores.h"

static portMUX_TYPE odometriaMux = portMUX_INITIALIZER_UNLOCKED;

static constexpr int32_t MEIA_CELULA_ENCODER = PASSO_CELULA_ENCODER / 2;
static constexpr float METROS_POR_UNIDADE = COMPRIMENTO_CELULA_MM / PASSO_CELULA_ENCODER / 1000.0f;
static constexpr int32_t AVANCO_PIVO_ENCODER = 30;

static int g_mazeRows = 4;
static int g_mazeCols = 4;
static StartPosition g_startPos = START_BOTTOM_LEFT;
static int g_row = 3;
static int g_col = 0;
static int g_goalRow = 0;
static int g_goalCol = 3;
static Heading g_heading = HEADING_NORTH;

static float g_distanceMeters = 0.0f;
static float g_speedMetersPerSec = 0.0f;
static bool g_goalReached = false;
static bool g_poseAlterada = false;

// Estado interno do trecho translacional atual
static int32_t g_ultimoDistMovMm = 0;
// Coordenadas do centro do robô nos eixos fixos da grade, em unidades do encoder.
static int32_t g_posicaoLinha = g_row * PASSO_CELULA_ENCODER;
static int32_t g_posicaoColuna = g_col * PASSO_CELULA_ENCODER;
static unsigned long g_ultimoTempoVelMs = 0;
static int32_t g_distVelRefMm = 0;

static int clampDim(int valor) {
  if (valor < MAZE_MIN_DIM) return MAZE_MIN_DIM;
  if (valor > MAZE_MAX_DIM) return MAZE_MAX_DIM;
  return valor;
}

static void deslocarLocked(Heading direcao, int32_t delta) {
  if (delta == 0 || g_goalReached) return;

  switch (direcao) {
    case HEADING_NORTH: g_posicaoLinha -= delta; break;
    case HEADING_SOUTH: g_posicaoLinha += delta; break;
    case HEADING_EAST:  g_posicaoColuna += delta; break;
    case HEADING_WEST:  g_posicaoColuna -= delta; break;
  }

  int linha = constrain((g_posicaoLinha + MEIA_CELULA_ENCODER) / PASSO_CELULA_ENCODER, 0, g_mazeRows - 1);
  int coluna = constrain((g_posicaoColuna + MEIA_CELULA_ENCODER) / PASSO_CELULA_ENCODER, 0, g_mazeCols - 1);
  if (linha == g_row && coluna == g_col) return;

  g_row = linha;
  g_col = coluna;
  g_poseAlterada = true;
  g_goalReached = g_row == g_goalRow && g_col == g_goalCol;
}

static void aplicarRotacaoHeadingLocked(int16_t graus) {
  if (graus == 180 || graus == -180) {
    g_heading = static_cast<Heading>((static_cast<uint8_t>(g_heading) + 2) % 4);
  } else if (graus < 0) {
    // Convenção do firmware (ratocego.ino): graus < 0 = curva à direita (horário: N -> E -> S -> W)
    g_heading = static_cast<Heading>((static_cast<uint8_t>(g_heading) + 1) % 4);
  } else if (graus > 0) {
    // Convenção do firmware (ratocego.ino): graus > 0 = curva à esquerda (anti-horário: N -> W -> S -> E)
    g_heading = static_cast<Heading>((static_cast<uint8_t>(g_heading) + 3) % 4);
  }
}

void odometriaConfigurarExecucao(int rows, int cols, StartPosition startPos) {
  int r = clampDim(rows);
  int c = clampDim(cols);

  portENTER_CRITICAL(&odometriaMux);
  g_mazeRows = r;
  g_mazeCols = c;
  g_startPos = startPos;

  // Convenção do grid (idêntica ao backend/frontend):
  // row = 0 é o topo, row = rows - 1 é a base; col = 0 é a esquerda, col = cols - 1 é a direita.
  // Em bottom_right o robô larga apontando para a esquerda (WEST); em bottom_left, para a direita (EAST).
  if (startPos == START_BOTTOM_RIGHT) {
    g_row = r - 1;
    g_col = c - 1;
    g_goalRow = 0;
    g_goalCol = 0;
    g_heading = HEADING_WEST;
  } else {
    g_row = r - 1;
    g_col = 0;
    g_goalRow = 0;
    g_goalCol = c - 1;
    g_heading = HEADING_EAST;
  }

  g_distanceMeters = 0.0f;
  g_speedMetersPerSec = 0.0f;
  g_goalReached = (g_row == g_goalRow && g_col == g_goalCol);
  g_poseAlterada = true;

  g_ultimoDistMovMm = 0;
  g_posicaoLinha = g_row * PASSO_CELULA_ENCODER;
  g_posicaoColuna = g_col * PASSO_CELULA_ENCODER;
  g_ultimoTempoVelMs = millis();
  g_distVelRefMm = 0;
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaAjustarOrientacaoLargada(uint8_t paredesIniciais) {
  bool temEsq    = (paredesIniciais & PAREDE_ESQUERDA) != 0;
  bool temFrente = (paredesIniciais & PAREDE_FRENTE) != 0;
  bool temDir    = (paredesIniciais & PAREDE_DIREITA) != 0;

  portENTER_CRITICAL(&odometriaMux);
  if (!temFrente) {
    if (g_startPos == START_BOTTOM_RIGHT) {
      if (!temEsq && temDir) {
        g_heading = HEADING_NORTH;
        g_poseAlterada = true;
      }
    } else {
      if (!temDir && temEsq) {
        g_heading = HEADING_NORTH;
        g_poseAlterada = true;
      }
    }
  }
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaRegistrarRecuo(int32_t recuo) {
  if (recuo <= 0) return;
  portENTER_CRITICAL(&odometriaMux);
  deslocarLocked(g_heading, -recuo);
  g_distanceMeters += recuo * METROS_POR_UNIDADE;
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaIniciarMovimentoFrente() {
  portENTER_CRITICAL(&odometriaMux);
  g_ultimoDistMovMm = 0;
  g_ultimoTempoVelMs = millis();
  g_distVelRefMm = 0;
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaAtualizarAvanco(int32_t distanciaMovimento) {
  unsigned long agora = millis();
  portENTER_CRITICAL(&odometriaMux);
  int32_t delta = distanciaMovimento - g_ultimoDistMovMm;
  if (delta > 0) {
    g_ultimoDistMovMm = distanciaMovimento;
    deslocarLocked(g_heading, delta);
    g_distanceMeters += delta * METROS_POR_UNIDADE;
  }

  unsigned long dtMs = agora - g_ultimoTempoVelMs;
  if (dtMs >= 100) {
    float velocidade = (g_ultimoDistMovMm - g_distVelRefMm) * METROS_POR_UNIDADE * 1000.0f / dtMs;
    g_speedMetersPerSec = 0.6f * velocidade + 0.4f * g_speedMetersPerSec;
    g_ultimoTempoVelMs = agora;
    g_distVelRefMm = g_ultimoDistMovMm;
  }
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaRegistrarParadaMovimento() {
  portENTER_CRITICAL(&odometriaMux);
  g_speedMetersPerSec = 0.0f;
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaAplicarGiro(int16_t graus) {
  portENTER_CRITICAL(&odometriaMux);
  if (!g_goalReached) {
    bool pivo = graus == -90 || graus == 90;
    // No arco de um pivô de 90°, o centro avança nos dois eixos.
    if (pivo) deslocarLocked(g_heading, AVANCO_PIVO_ENCODER);
    aplicarRotacaoHeadingLocked(graus);
    if (pivo) deslocarLocked(g_heading, AVANCO_PIVO_ENCODER);
    g_poseAlterada = true;
  }
  portEXIT_CRITICAL(&odometriaMux);
}

bool odometriaObjetivoAlcancado(void) {
  bool alcancado;
  portENTER_CRITICAL(&odometriaMux);
  alcancado = g_goalReached;
  portEXIT_CRITICAL(&odometriaMux);
  return alcancado;
}

OdometriaSnapshot odometriaObterSnapshot(bool limparFlagAlterada) {
  OdometriaSnapshot snap;
  portENTER_CRITICAL(&odometriaMux);
  snap.mazeRows = g_mazeRows;
  snap.mazeCols = g_mazeCols;
  snap.startPos = g_startPos;
  snap.row = g_row;
  snap.col = g_col;
  snap.goalRow = g_goalRow;
  snap.goalCol = g_goalCol;
  snap.heading = g_heading;
  snap.distanceMeters = g_distanceMeters;
  snap.speedMetersPerSec = g_speedMetersPerSec;
  snap.goalReached = g_goalReached;
  snap.poseAlterada = g_poseAlterada;
  if (limparFlagAlterada) {
    g_poseAlterada = false;
  }
  portEXIT_CRITICAL(&odometriaMux);
  return snap;
}

const char* headingToString(Heading heading) {
  switch (heading) {
    case HEADING_NORTH: return "NORTH";
    case HEADING_EAST:  return "EAST";
    case HEADING_SOUTH: return "SOUTH";
    case HEADING_WEST:  return "WEST";
    default:            return "NORTH";
  }
}

const char* startPositionToString(StartPosition pos) {
  return (pos == START_BOTTOM_RIGHT) ? "bottom_right" : "bottom_left";
}
