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
static constexpr size_t CAPACIDADE_FILA = 128;
// Uma atualização pode atravessar até MAZE_MAX_DIM - 1 divisas antes da próxima verificação.
static constexpr size_t LIMITE_FILA = CAPACIDADE_FILA - 2 * MAZE_MAX_DIM - 4;
static OdometriaSnapshot g_transicoes[CAPACIDADE_FILA];
static size_t g_inicioFila = 0;
static size_t g_tamanhoFila = 0;
static bool g_registrarTransicoes = false;
static bool g_filaExcedeu = false;

// Estado interno do trecho translacional atual
static int32_t g_ultimoDeslocamento = 0;
// Coordenadas do centro do robô nos eixos fixos da grade, em unidades do encoder.
static int32_t g_posicaoLinha = g_row * PASSO_CELULA_ENCODER;
static int32_t g_posicaoColuna = g_col * PASSO_CELULA_ENCODER;
static unsigned long g_ultimoTempoVelMs = 0;
static float g_distVelRefMetros = 0.0f;

static int clampDim(int valor) {
  if (valor < MAZE_MIN_DIM) return MAZE_MIN_DIM;
  if (valor > MAZE_MAX_DIM) return MAZE_MAX_DIM;
  return valor;
}

static OdometriaSnapshot snapshotLocked() {
  return {g_mazeRows, g_mazeCols, g_startPos, g_row, g_col, g_goalRow, g_goalCol, g_heading,
          g_distanceMeters, g_speedMetersPerSec, g_goalReached, millis()};
}

static void registrarTransicaoLocked() {
  if (!g_registrarTransicoes) return;
  if (g_tamanhoFila >= CAPACIDADE_FILA) {
    g_filaExcedeu = true;
    return;
  }

  size_t fim = (g_inicioFila + g_tamanhoFila) % CAPACIDADE_FILA;
  g_transicoes[fim] = snapshotLocked();
  ++g_tamanhoFila;
}

static bool deslocarLocked(Heading direcao, int32_t delta) {
  if (delta == 0 || g_goalReached) return false;

  switch (direcao) {
    case HEADING_NORTH: g_posicaoLinha -= delta; break;
    case HEADING_SOUTH: g_posicaoLinha += delta; break;
    case HEADING_EAST:  g_posicaoColuna += delta; break;
    case HEADING_WEST:  g_posicaoColuna -= delta; break;
  }

  int linha = constrain((g_posicaoLinha + MEIA_CELULA_ENCODER) / PASSO_CELULA_ENCODER, 0, g_mazeRows - 1);
  int coluna = constrain((g_posicaoColuna + MEIA_CELULA_ENCODER) / PASSO_CELULA_ENCODER, 0, g_mazeCols - 1);
  bool mudouCelula = linha != g_row || coluna != g_col;
  while ((g_row != linha || g_col != coluna) && !g_goalReached) {
    if (g_row != linha) g_row += g_row < linha ? 1 : -1;
    else g_col += g_col < coluna ? 1 : -1;
    g_goalReached = g_row == g_goalRow && g_col == g_goalCol;
    registrarTransicaoLocked();
  }
  return mudouCelula;
}

static Heading headingAposGiroLocked(int16_t graus) {
  if (graus == 180 || graus == -180) return static_cast<Heading>((g_heading + 2) % 4);
  if (graus < 0) return static_cast<Heading>((g_heading + 1) % 4);
  if (graus > 0) return static_cast<Heading>((g_heading + 3) % 4);
  return g_heading;
}

static int32_t distanciaProximaCelulaLocked(Heading direcao) {
  int32_t desvioLinha = g_posicaoLinha - g_row * PASSO_CELULA_ENCODER;
  int32_t desvioColuna = g_posicaoColuna - g_col * PASSO_CELULA_ENCODER;
  switch (direcao) {
    case HEADING_NORTH: if (g_row > 0) return MEIA_CELULA_ENCODER + desvioLinha + 1; break;
    case HEADING_SOUTH: if (g_row + 1 < g_mazeRows) return MEIA_CELULA_ENCODER - desvioLinha; break;
    case HEADING_EAST: if (g_col + 1 < g_mazeCols) return MEIA_CELULA_ENCODER - desvioColuna; break;
    case HEADING_WEST: if (g_col > 0) return MEIA_CELULA_ENCODER + desvioColuna + 1; break;
  }
  return PASSO_CELULA_ENCODER;
}

void odometriaConfigurarExecucao(int rows, int cols, StartPosition startPos, bool registrarTransicoes) {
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
  g_inicioFila = 0;
  g_tamanhoFila = 0;
  g_registrarTransicoes = registrarTransicoes;
  g_filaExcedeu = false;

  g_ultimoDeslocamento = 0;
  g_posicaoLinha = g_row * PASSO_CELULA_ENCODER;
  g_posicaoColuna = g_col * PASSO_CELULA_ENCODER;
  g_ultimoTempoVelMs = millis();
  g_distVelRefMetros = 0.0f;
  registrarTransicaoLocked();
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaAjustarOrientacaoLargada(uint8_t paredesIniciais) {
  bool temEsq    = (paredesIniciais & PAREDE_ESQUERDA) != 0;
  bool temFrente = (paredesIniciais & PAREDE_FRENTE) != 0;
  bool temDir    = (paredesIniciais & PAREDE_DIREITA) != 0;

  portENTER_CRITICAL(&odometriaMux);
  bool apontaNorte = g_startPos == START_BOTTOM_RIGHT ? !temEsq && temDir : !temDir && temEsq;
  if (!temFrente && apontaNorte && g_heading != HEADING_NORTH) {
    g_heading = HEADING_NORTH;
    registrarTransicaoLocked();
  }
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaIniciarTranslacao() {
  portENTER_CRITICAL(&odometriaMux);
  g_ultimoDeslocamento = 0;
  g_ultimoTempoVelMs = millis();
  g_distVelRefMetros = g_distanceMeters;
  portEXIT_CRITICAL(&odometriaMux);
}

void odometriaAtualizarTranslacao(int32_t deslocamento) {
  unsigned long agora = millis();
  portENTER_CRITICAL(&odometriaMux);
  int32_t delta = deslocamento - g_ultimoDeslocamento;
  g_ultimoDeslocamento = deslocamento;
  g_distanceMeters += abs(delta) * METROS_POR_UNIDADE;

  unsigned long dtMs = agora - g_ultimoTempoVelMs;
  if (dtMs >= 100) {
    float velocidade = (g_distanceMeters - g_distVelRefMetros) * 1000.0f / dtMs;
    g_speedMetersPerSec = 0.6f * velocidade + 0.4f * g_speedMetersPerSec;
    g_ultimoTempoVelMs = agora;
    g_distVelRefMetros = g_distanceMeters;
  }
  deslocarLocked(g_heading, delta);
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
    Heading orientacaoFinal = headingAposGiroLocked(graus);
    if (graus == -90 || graus == 90) {
      constexpr int32_t raio = AVANCO_PIVO_ENCODER;
      int32_t divisaNaFrente = distanciaProximaCelulaLocked(g_heading);
      int32_t divisaNaSaida = distanciaProximaCelulaLocked(orientacaoFinal);
      int32_t restanteNaSaida = raio - divisaNaSaida;
      // No arco, x = r sen(ângulo) e y = r (1 - cos(ângulo)).
      bool cruzaSaidaPrimeiro = divisaNaFrente <= raio && divisaNaSaida <= raio &&
          divisaNaFrente * divisaNaFrente + restanteNaSaida * restanteNaSaida > raio * raio;
      Heading primeiroEixo = cruzaSaidaPrimeiro ? orientacaoFinal : g_heading;
      Heading segundoEixo = cruzaSaidaPrimeiro ? g_heading : orientacaoFinal;
      deslocarLocked(primeiroEixo, raio);
      g_heading = orientacaoFinal;
      if (!deslocarLocked(segundoEixo, raio)) registrarTransicaoLocked();
    } else if (orientacaoFinal != g_heading) {
      g_heading = orientacaoFinal;
      registrarTransicaoLocked();
    }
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

OdometriaSnapshot odometriaObterSnapshot() {
  portENTER_CRITICAL(&odometriaMux);
  OdometriaSnapshot snap = snapshotLocked();
  portEXIT_CRITICAL(&odometriaMux);
  return snap;
}

bool odometriaObterAmostraTelemetria(OdometriaSnapshot& amostra) {
  portENTER_CRITICAL(&odometriaMux);
  bool temTransicao = g_tamanhoFila > 0;
  amostra = temTransicao ? g_transicoes[g_inicioFila] : snapshotLocked();
  portEXIT_CRITICAL(&odometriaMux);
  return temTransicao;
}

void odometriaConfirmarTransicao() {
  portENTER_CRITICAL(&odometriaMux);
  if (g_tamanhoFila > 0) {
    g_inicioFila = (g_inicioFila + 1) % CAPACIDADE_FILA;
    --g_tamanhoFila;
  }
  portEXIT_CRITICAL(&odometriaMux);
}

bool odometriaFilaNoLimite() {
  portENTER_CRITICAL(&odometriaMux);
  bool noLimite = g_filaExcedeu || g_tamanhoFila >= LIMITE_FILA;
  portEXIT_CRITICAL(&odometriaMux);
  return noLimite;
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
