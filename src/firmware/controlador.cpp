#include "controlador.h"
#include "motores.h"
#include "odometria.h"
#include "sensores.h"

ESP32Encoder encoder_esquerda;
ESP32Encoder encoder_direita;

namespace {
// As distâncias das manobras usam a escala empírica HalfQuad (72 unidades/célula).
constexpr int CNT_POR_1000_UNIDADES = 4341;
constexpr int CNT_POR_360_GRAUS = 615;
constexpr int AVANCO_POS_BORDA = 28;
constexpr int AVANCO_POS_BORDA_SAIDA_CURVA = 15;
constexpr int DIST_MIN_PAREDE_SAIDA = 5;
constexpr int DIST_MIN_BORDA_POS_CURVA = 10;
constexpr int DIST_SAIR_CURVA_COM_RE = 28;
constexpr int DIST_SAIR_CURVA_SEM_RE = 14;
constexpr int GRAUS_MEDIDOS_MEIA_VOLTA = 240;
constexpr unsigned long TEMPO_TRAVAMENTO_MS = 400;
constexpr int PULSOS_MIN_PROGRESSO = 4;
constexpr unsigned long TEMPO_MAX_CORREDOR_MS = 30000;
constexpr unsigned long TEMPO_MAX_MANOBRA_MS = 3000;
constexpr int DIST_RE_DESATOLAR = 35;
constexpr unsigned long TEMPO_MAX_RE_MS = 700;
constexpr int DIST_MAX_ALINHAMENTO = 45;
constexpr unsigned long TEMPO_MAX_ALINHAMENTO_MS = 350;
constexpr float KP_SYNC = 0.4f;
constexpr float KP_LATERAL = 0.5f;
constexpr int RAMPA_CORRECAO_PWM = 4;

enum class Movimento { Reta, Corredor, SaidaCurva, Re, AlinharRe, Direita, Esquerda, MeiaVolta };
enum class Fim { Alvo, Parede, Borda, DireitaAberta, Travou, Interrompido };
struct Resultado {
  Fim motivo;
  int32_t distancia;
};

bool recuperacaoUsada = false;
int32_t progressoAposRe = 0;

int32_t distanciaEmUnidades(int32_t encE, int32_t encD) {
  return ((encE + encD) / 2) * 1000 / CNT_POR_1000_UNIDADES;
}

bool movimentoFrente(Movimento movimento) {
  return movimento == Movimento::Reta || movimento == Movimento::Corredor ||
         movimento == Movimento::SaidaCurva;
}

void aplicarPotencia(Movimento movimento, int32_t encE, int32_t encD,
                     int32_t falta, int32_t& offsetEnc, int& correcao) {
  int32_t diferenca = encE - encD;
  int sync = constrain((int)(KP_SYNC * diferenca), -25, 25);

  if (movimento == Movimento::Direita || movimento == Movimento::Esquerda) {
    int pwm = map(constrain(falta, 0, 30), 0, 30, 80, 120);
    if (movimento == Movimento::Direita) setMotores(pwm, 0);
    else setMotores(0, pwm);
  } else if (movimento == Movimento::MeiaVolta) {
    int reducao = 30 - constrain((int)falta, 0, 30);
    setMotores(145 - sync - reducao, -(185 + sync - reducao));
  } else if (movimento == Movimento::AlinharRe) {
    setMotores(-80, -80);
  } else if (movimento == Movimento::Re) {
    setMotores(-constrain(85 - sync, 70, 120), -constrain(85 + sync, 70, 120));
  } else {
    bool saidaCurva = movimento == Movimento::SaidaCurva;
    int limite = saidaCurva ? 22 : 15;
    int pwm = saidaCurva ? 58 : 65;

    int16_t erroLateral = 0;
    int alvoCorrecao;
    if (movimento != Movimento::Reta && getErroSensores(paredes, erroLateral)) {
      offsetEnc = diferenca;
      alvoCorrecao = (int)(KP_LATERAL * erroLateral);
    } else {
      alvoCorrecao = (int)(KP_SYNC * (diferenca - offsetEnc));
    }
    alvoCorrecao = constrain(alvoCorrecao, -limite, limite);
    correcao += constrain(alvoCorrecao - correcao, -RAMPA_CORRECAO_PWM, RAMPA_CORRECAO_PWM);
    setMotores(pwm - correcao, pwm + correcao);
  }
}

Resultado mover(Movimento movimento, int32_t alvo, unsigned long tempoMaximo = TEMPO_MAX_MANOBRA_MS,
                int32_t minSaidaCurva = 0) {
  bool frente = movimentoFrente(movimento);
  bool re = movimento == Movimento::Re || movimento == Movimento::AlinharRe;
  bool pivotDireita = movimento == Movimento::Direita;
  bool pivotEsquerda = movimento == Movimento::Esquerda;
  bool rotacao = !frente && !re;

  int64_t inicioEncE = encoder_esquerda.getCount();
  int64_t inicioEncD = encoder_direita.getCount();
  if (frente) odometriaIniciarMovimentoFrente();

  unsigned long inicio = millis();
  unsigned long pulsoE = inicio;
  unsigned long pulsoD = inicio;
  int32_t refE = 0, refD = 0, offsetEnc = 0;
  int correcao = 0;
  int32_t distancia = 0, distAnterior = 0, distComParedeDir = 0;
  bool confirmouParedeDir = false;
  Fim fim = Fim::Interrompido;

  while (controleRodando()) {
    atualizarEntradasControle();
    if (!controleRodando()) break;
    if (sensoresNoPisoADC()) {
      pararMotores();
      delay(TS);
      continue;
    }

    int32_t encE = llabs(encoder_esquerda.getCount() - inicioEncE);
    int32_t encD = llabs(encoder_direita.getCount() - inicioEncD);
    int32_t pulsosMedios = (encE + encD) / 2;
    distancia = distanciaEmUnidades(encE, encD);
    int32_t pulsosGiro = pulsosMedios;
    if (pivotDireita) pulsosGiro = max<int32_t>(0, encE - encD) / 2;
    if (pivotEsquerda) pulsosGiro = max<int32_t>(0, encD - encE) / 2;
    int32_t progresso = rotacao ? pulsosGiro * 360 / CNT_POR_360_GRAUS : distancia;

    if (frente) {
      odometriaAtualizarAvanco(distancia);
      if (odometriaObjetivoAlcancado()) break;
      if (paredes & PAREDE_FRENTE) {
        fim = Fim::Parede;
        break;
      }
    } else if (movimento == Movimento::Re && (paredes & PAREDE_TRASEIRA)) {
      fim = Fim::Parede;
      break;
    }

    bool temDir = paredes & PAREDE_DIREITA;
    if (movimento == Movimento::Corredor && !temDir) {
      fim = Fim::Borda;
      break;
    }
    if (movimento == Movimento::SaidaCurva) {
      if (temDir) {
        distComParedeDir += distancia - distAnterior;
        confirmouParedeDir |= distComParedeDir >= DIST_MIN_PAREDE_SAIDA;
      } else if (distancia < DIST_MIN_BORDA_POS_CURVA || !confirmouParedeDir) {
        distComParedeDir = 0;
        confirmouParedeDir = false;
      }

      if (!temDir && confirmouParedeDir && distancia >= DIST_MIN_BORDA_POS_CURVA) {
        fim = Fim::Borda;
        break;
      }
      if (!temDir && !confirmouParedeDir && distancia >= minSaidaCurva) {
        fim = Fim::DireitaAberta;
        break;
      }
    }
    distAnterior = distancia;

    unsigned long agora = millis();
    if (encE >= refE + PULSOS_MIN_PROGRESSO) {
      refE = encE;
      pulsoE = agora;
    }
    if (encD >= refD + PULSOS_MIN_PROGRESSO) {
      refD = encD;
      pulsoD = agora;
    }
    if (movimento == Movimento::AlinharRe) {
      bool contato = agora - inicio >= 150 && agora - pulsoE >= 100 && agora - pulsoD >= 100;
      if (contato || agora - inicio >= tempoMaximo || progresso >= alvo) {
        fim = Fim::Alvo;
        break;
      }
    } else {
      bool rodaEsqTravou = !pivotEsquerda && agora - pulsoE >= TEMPO_TRAVAMENTO_MS;
      bool rodaDirTravou = !pivotDireita && agora - pulsoD >= TEMPO_TRAVAMENTO_MS;
      bool meiaVoltaDesequilibrada = movimento == Movimento::MeiaVolta &&
                                     min(encE, encD) * 2 < max(encE, encD);
      if (progresso >= alvo && !meiaVoltaDesequilibrada && !rodaEsqTravou && !rodaDirTravou) {
        fim = movimento == Movimento::Corredor ? Fim::Travou : Fim::Alvo;
        break;
      }
      if (rodaEsqTravou || rodaDirTravou || agora - inicio >= tempoMaximo || progresso >= alvo) {
        fim = Fim::Travou;
        break;
      }
    }
    if (!controleRodando()) break;
    aplicarPotencia(movimento, encE, encD, alvo - progresso, offsetEnc, correcao);
    delay(TS);
  }

  pararMotores();
  if (fim != Fim::Interrompido) {
    aguardarControle(rotacao ? 60 : 40);
    if (!rotacao) {
      int32_t encE = llabs(encoder_esquerda.getCount() - inicioEncE);
      int32_t encD = llabs(encoder_direita.getCount() - inicioEncD);
      distancia = max(distancia, distanciaEmUnidades(encE, encD));
      if (frente) odometriaAtualizarAvanco(distancia);
    }
  }
  if (frente) odometriaRegistrarParadaMovimento();
  return {fim, distancia};
}

bool avancar(Movimento movimento, int32_t alvo, int32_t minSaidaCurva = 0) {
  unsigned long limite = movimento == Movimento::Corredor ? TEMPO_MAX_CORREDOR_MS : TEMPO_MAX_MANOBRA_MS;
  Resultado resultado = mover(movimento, alvo, limite, minSaidaCurva);
  if (recuperacaoUsada) {
    progressoAposRe += resultado.distancia;
    if (progressoAposRe >= PASSO_CELULA_ENCODER) recuperacaoUsada = false;
  }
  if (!controleRodando() || odometriaObjetivoAlcancado()) return false;

  if (resultado.motivo == Fim::Travou) {
    if (recuperacaoUsada || (paredes & PAREDE_TRASEIRA)) {
      pararPorFalha("avanco travado sem recuperacao segura");
      return false;
    }

    // Uma tentativa por trecho, com o sensor traseiro ativo também durante a ré.
    recuperacaoUsada = true;
    Serial.println("[CONTROLE] Avanco travado. Tentando um recuo.");
    Resultado recuo = mover(Movimento::Re, DIST_RE_DESATOLAR, TEMPO_MAX_RE_MS);
    odometriaRegistrarRecuo(recuo.distancia);
    progressoAposRe = -recuo.distancia;
    if (controleRodando() && (recuo.distancia < 2 || recuo.motivo == Fim::Travou)) {
      pararPorFalha("recuo de recuperacao insuficiente");
    }
  }
  return resultado.motivo == Fim::Borda && controleRodando() && !(paredes & PAREDE_FRENTE);
}

void alinharSeHouverParede() {
  if (!controleRodando() || !(paredes & PAREDE_TRASEIRA)) return;
  Resultado recuo = mover(Movimento::AlinharRe, DIST_MAX_ALINHAMENTO, TEMPO_MAX_ALINHAMENTO_MS);
  odometriaRegistrarRecuo(recuo.distancia);
}
} // namespace

void resetControlador() {
  recuperacaoUsada = false;
  progressoAposRe = 0;
}

void FRENTE_ATE_EVENTO() {
  OdometriaSnapshot pose = odometriaObterSnapshot();
  int limite = max(pose.mazeRows, pose.mazeCols) * PASSO_CELULA_ENCODER;
  if (avancar(Movimento::Corredor, limite)) {
    avancar(Movimento::Reta, AVANCO_POS_BORDA);
  }
}

void curva(int16_t graus, bool alinharAtras) {
  if (!controleRodando()) return;
  Movimento movimento = graus < 0 ? Movimento::Direita : Movimento::Esquerda;
  if (mover(movimento, abs(graus)).motivo != Fim::Alvo) {
    if (controleRodando()) pararPorFalha("giro de 90 graus incompleto");
    return;
  }

  if (!controleRodando()) return;
  odometriaAplicarGiro(graus);
  if (odometriaObjetivoAlcancado()) return;

  bool alinhar = alinharAtras && (paredes & PAREDE_TRASEIRA);
  if (alinhar) alinharSeHouverParede();
  int minSaida = alinhar ? DIST_SAIR_CURVA_COM_RE : DIST_SAIR_CURVA_SEM_RE;
  if (controleRodando() && avancar(Movimento::SaidaCurva, PASSO_CELULA_ENCODER, minSaida)) {
    avancar(Movimento::Reta, AVANCO_POS_BORDA_SAIDA_CURVA);
  }
}

void giro180() {
  if (!controleRodando()) return;
  if (mover(Movimento::MeiaVolta, GRAUS_MEDIDOS_MEIA_VOLTA).motivo != Fim::Alvo) {
    if (controleRodando()) pararPorFalha("meia-volta incompleta");
    return;
  }

  if (!controleRodando()) return;
  odometriaAplicarGiro(180);
  alinharSeHouverParede();
}
