#ifndef CONTROLADOR_H_
#define CONTROLADOR_H_

#include <atomic>
#include <ESP32Encoder.h>

constexpr int C1_ENC_E = 32;
constexpr int C2_ENC_E = 33;
constexpr int C1_ENC_D = 25;
constexpr int C2_ENC_D = 26;

constexpr int TS = 10;
constexpr int PASSO_CELULA_ENCODER = 72;
constexpr float COMPRIMENTO_CELULA_MM = 165.0f;

extern ESP32Encoder encoder_esquerda;
extern ESP32Encoder encoder_direita;
enum class EstadoControle { Parado, Preparando, Rodando, Parando };
extern std::atomic<EstadoControle> estadoControle;

inline bool controleRodando() {
  return estadoControle == EstadoControle::Rodando;
}
extern uint8_t paredes;

void atualizarEntradasControle();
void aguardarControle(unsigned long duracaoMs);
void pararPorFalha(const char* motivo);
void resetControlador();
void FRENTE_ATE_EVENTO();
void curva(int16_t graus, bool alinharAtras);
void giro180();

#endif
