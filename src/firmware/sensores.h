#ifndef SENSORES_H_
#define SENSORES_H_

#include <Arduino.h>

#define FRONTAL_RECEPTOR 34
#define TRASEIRO_RECEPTOR 35
#define DIREITO_RECEPTOR 36
#define ESQUERDO_RECEPTOR 39

constexpr uint8_t PAREDE_DIREITA = 0b0001;
constexpr uint8_t PAREDE_FRENTE  = 0b0010;
constexpr uint8_t PAREDE_ESQUERDA = 0b0100;
constexpr uint8_t PAREDE_TRASEIRA = 0b1000;

uint8_t getSensoresParede();
bool sensoresNoPisoADC();
bool sensoresPossivelmenteSaturados();
bool getErroSensores(uint8_t paredes, int16_t& erro);

extern int16_t FRONTAL;
extern int16_t ESQUERDO;
extern int16_t DIREITO;
extern int16_t TRASEIRO;

#endif
