#ifndef ODOMETRIA_H_
#define ODOMETRIA_H_

#include <Arduino.h>
#include <stdint.h>

enum Heading : uint8_t {
  HEADING_NORTH = 0,
  HEADING_EAST  = 1,
  HEADING_SOUTH = 2,
  HEADING_WEST  = 3
};

enum StartPosition : uint8_t {
  START_BOTTOM_LEFT  = 0,
  START_BOTTOM_RIGHT = 1
};

struct OdometriaSnapshot {
  int mazeRows;
  int mazeCols;
  StartPosition startPos;
  int row;
  int col;
  int goalRow;
  int goalCol;
  Heading heading;
  float distanceMeters;
  float speedMetersPerSec;
  bool goalReached;
  unsigned long capturaMs;
};

// Inicializa/reseta a odometria para uma nova execução do labirinto (1..18 x 1..18)
void odometriaConfigurarExecucao(int rows, int cols, StartPosition startPos, bool registrarTransicoes = false);

// Ajusta automaticamente a orientação inicial na largada caso os sensores IR
// indiquem que o robô foi posicionado apontando para NORTH no canto inicial
void odometriaAjustarOrientacaoLargada(uint8_t paredesIniciais);

// Recebe o deslocamento desde o início da manobra, positivo para frente.
void odometriaIniciarTranslacao();
void odometriaAtualizarTranslacao(int32_t deslocamento);
void odometriaRegistrarParadaMovimento();

// Atualiza a orientação após o controlador confirmar o giro pelos encoders.
void odometriaAplicarGiro(int16_t graus);

// Verifica se a célula objetivo do labirinto foi alcançada
bool odometriaObjetivoAlcancado(void);

OdometriaSnapshot odometriaObterSnapshot();

// A fila tem um consumidor. A primeira transição fica disponível até a confirmação.
bool odometriaObterAmostraTelemetria(OdometriaSnapshot& amostra);
void odometriaConfirmarTransicao();
bool odometriaFilaNoLimite();

// Utilitários de conversão para string (compatíveis com o backend)
const char* headingToString(Heading heading);
const char* startPositionToString(StartPosition pos);

#endif // ODOMETRIA_H_
