# Firmware — Rato Cego (ESP32)

Firmware embarcado do robô **Micromouse ("Rato Cego")** desenvolvido para **ESP32** com arquitetura **FreeRTOS Dual-Core**:
- **Core 1 (`loop()`, ciclo nominal de 10 ms)**: Navegação, leitura dos quatro sensores IR e dos encoders, controle de potência dos motores e odometria. O acionamento dos motores pertence a esse fluxo, inclusive nas paradas remotas.
- **Core 0 (`taskComunicacaoCore0`)**: Conexão Wi-Fi (`WIFI_STA`), cliente MQTT (`PubSubClient`) para comandos remotos (`start` / `interrupt`) e publicação de telemetria (`4 Hz`), além do monitoramento elétrico via barramento I²C (**INA219**).

---

## 1. Estrutura dos Arquivos

| Arquivo | Responsabilidade |
| :--- | :--- |
| [`ratocego.ino`](ratocego.ino) | Inicialização, botão `BOOT`, decisões do seguidor de parede direita e encerramento da corrida. |
| [`controlador.h`](controlador.h) / [`controlador.cpp`](controlador.cpp) | Correção lateral, sincronização dos encoders, limites de manobra, recuperação de travamentos e curvas. |
| [`motores.h`](motores.h) / [`motores.cpp`](motores.cpp) | Acionamento PWM dos motores DC N20. |
| [`sensores.h`](sensores.h) / [`sensores.cpp`](sensores.cpp) | Leitura analógica dos 4 fototransistores IR (`FRONTAL`, `TRASEIRO`, `DIREITO`, `ESQUERDO`) e cálculo do erro lateral. |
| [`odometria.h`](odometria.h) / [`odometria.cpp`](odometria.cpp) | Observador passivo *thread-safe* de posição `(row, column)` em células de `16,5 × 16,5 cm`, orientação (`NORTH`, `EAST`, `SOUTH`, `WEST`), distância percorrida (`m`) e velocidade média (`m/s`). |
| [`wifi_controle.h`](wifi_controle.h) / [`wifi_controle.cpp`](wifi_controle.cpp) | Task FreeRTOS no Core 0 para gerenciamento de Wi-Fi, protocolo MQTT com o backend e leitura do sensor elétrico INA219. |
| [`config_mqtt.h`](config_mqtt.h) | Configurações de rede Wi-Fi, IP/credenciais do broker MQTT, pinos I²C e constantes de temporização. |
| [`upload_esp32.ps1`](upload_esp32.ps1) | Script PowerShell automatizado para compilar e gravar o firmware no ESP32 via `arduino-cli`. |

---

## 2. Pré-requisitos e O Que Instalar

1. **[Arduino IDE 2.x](https://www.arduino.cc/en/software)** instalada no Windows.
2. **Driver USB-Serial CH340 / CP210x** (para que o ESP32 apareça como porta `COM` no Gerenciador de Dispositivos).
3. **Pacote de placas ESP32 versão `3.3.13`** na Arduino IDE:
   - Em *File → Preferences → Additional boards manager URLs*, adicione:
     ```text
     https://espressif.github.io/arduino-esp32/package_esp32_index.json
     ```
   - Em *Tools → Board → Boards Manager*, procure por **`esp32` by Espressif Systems** e instale a versão **`3.3.13`**.
   > **Importante:** Utilize a versão **`3.3.13`** (baseada no ESP-IDF 5). A versão `4.0.0` remove constantes legadas do periférico PCNT utilizadas pela biblioteca `ESP32Encoder`.
4. **Bibliotecas obrigatórias** (instale pelo *Library Manager* da Arduino IDE):
   - **`ESP32Encoder`** (by Kevin Harrington / madhephaestus)
   - **`PubSubClient`** (by Nick O'Leary)
   - **`ArduinoJson`** (by Benoit Blanchon, v7.x)
   - **`Adafruit INA219`** (by Adafruit) + **`Adafruit BusIO`**

---

## 3. Configuração de Rede e MQTT (`config_mqtt.h`)

Antes de gravar o firmware, edite o arquivo [`config_mqtt.h`](config_mqtt.h):

1. Descubra o IPv4 da máquina onde o broker Mosquitto (Docker) está rodando:
   ```powershell
   ipconfig
   ```
2. Atualize as constantes em [`config_mqtt.h`](config_mqtt.h):
   ```cpp
   // Rede Wi-Fi 2.4 GHz (mesma rede local do computador com Docker)
   #define WIFI_SSID "NOME_DO_WIFI"
   #define WIFI_PASSWORD "SENHA_DO_WIFI"

   // IP local do computador onde o container Mosquitto está rodando na porta 1883
   #define MQTT_BROKER_HOST "192.168.15.155"
   #define MQTT_BROKER_PORT 1883
   #define MQTT_USERNAME "ratocego"
   #define MQTT_PASSWORD "teste123" // Deve ser idêntica ao MQTT_PASSWORD de src/backend/.env
   ```

---

## 4. Como Compilar e Gravar no ESP32

### Opção A — Script PowerShell Automatizado (Recomendado no Windows)

O script [`upload_esp32.ps1`](upload_esp32.ps1) mapeia automaticamente uma unidade virtual (`R:`) para contornar o bug do compilador GCC do ESP32 com nomes de usuário do Windows que possuem acento, compila o projeto e detecta a porta `COM` do ESP32:

1. Conecte o ESP32 via USB e **feche o Monitor Serial** da Arduino IDE.
2. No PowerShell, execute a partir da raiz do repositório (ou de `src/firmware`):
   ```powershell
   powershell -ExecutionPolicy Bypass -File src\firmware\upload_esp32.ps1
   ```
   - Para especificar a porta manualmente (ex.: `COM9`):
     ```powershell
     powershell -ExecutionPolicy Bypass -File src\firmware\upload_esp32.ps1 -Port COM9
     ```
   - Para apenas validar a compilação sem gravar:
     ```powershell
     powershell -ExecutionPolicy Bypass -File src\firmware\upload_esp32.ps1 -CompileOnly
     ```

### Opção B — Pela Arduino IDE

1. Abra [`ratocego.ino`](ratocego.ino) na Arduino IDE.
2. Selecione a placa **ESP32 Dev Module** (*Tools → Board → esp32 → ESP32 Dev Module*).
3. Selecione a porta serial correspondente (*Tools → Port*).
4. Clique em **Upload**.

---

## 5. Como Rodar Integrado com o Backend e o Frontend

1. **Suba o Backend, Banco PostgreSQL e Broker Mosquitto** (em [`src/backend`](../backend)):
   - Certifique-se de que `src/backend/.env` contém o mesmo `MQTT_USERNAME` e `MQTT_PASSWORD` definidos em [`config_mqtt.h`](config_mqtt.h).
   - Execute:
     ```powershell
     cd src\backend
     docker compose up -d --build
     ```
2. **Suba o Frontend Web** (em [`src/frontend`](../frontend)):
   ```powershell
   cd src\frontend
   npm install
   npm run dev
   ```
   Acesse `http://localhost:5173`.
3. **Ligue o Robô (ESP32)**:
   - Pelo Monitor Serial (`115200 baud`), confirme as mensagens:
     - `[WIFI] Conectado! IP do ESP32: ...`
     - `[MQTT] Conectado ao broker Mosquitto!`
   - Na interface web (`http://localhost:5173`), escolha as dimensões do labirinto (até `18×18`), a posição de largada (`bottom_left` ou `bottom_right`) e clique em **Iniciar** ou **Interromper**.

---

## 6. Pinagem Utilizada no ESP32

| Subsistema | Sinal | Pino GPIO (ESP32) |
| :--- | :--- | :--- |
| **Sensores IR (ADC1)** | Frontal / Traseiro / Direito / Esquerdo | `GPIO 34` / `GPIO 35` / `GPIO 36` / `GPIO 39` |
| **Motor Esquerdo** | `PWM_E` / `IN1_E` / `IN2_E` | `GPIO 23` / `GPIO 16` / `GPIO 17` |
| **Motor Direito** | `PWM_D` / `IN3_D` / `IN4_D` | `GPIO 27` / `GPIO 19` / `GPIO 18` |
| **Encoder Esquerdo** | `C1_ENC_E` / `C2_ENC_E` | `GPIO 32` / `GPIO 33` |
| **Encoder Direito** | `C1_ENC_D` / `C2_ENC_D` | `GPIO 25` / `GPIO 26` |
| **Sensor Elétrico INA219 (I²C)** | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` |
| **Interface Local** | Botão `BOOT` / LED Azul | `GPIO 0` / `GPIO 2` |

---

## 7. Validação em bancada e na pista

Os testes em Linux executam o controlador, o loop, a odometria e os filtros com leituras de sensores e pulsos de encoder simulados.

```bash
bash src/firmware/tests/host/run.sh
```

1. Com bateria carregada e rodas suspensas, confirme o sentido das duas rodas, o BOOT e a interrupção via MQTT. Os dois encoders devem contar negativamente na leitura bruta durante o avanço e positivamente durante a ré. As constantes `POLARIDADE_ENCODER_E` e `POLARIDADE_ENCODER_D` em `controlador.cpp` convertem essa leitura para o sentido do chassi. Em seguida, confira no chão o ângulo de cada pivô de 90° e da meia-volta. O alvo legado da meia-volta é 240 na conversão angular do encoder. O ângulo real depende da geometria e da aderência.
2. Use um corredor reto e marque a troca de cada célula na interface. Comece no centro da célula de largada, apontando para leste em `bottom_left` ou oeste em `bottom_right`. O ajuste automático para norte usa as paredes laterais e pode ser ambíguo. A escala corrente usa 72 unidades do encoder para 165 mm. O passo de 180 mm também aparece nos registros de integração. Meça o passo entre centros e o deslocamento correspondente dos encoders na pista usada.
3. Teste um canto aberto, um canto fechado e um beco. A saída inicial após um pivô usa o passo de uma célula do encoder e termina antes se encontrar parede frontal ou abertura à direita. A odometria acumula linha e coluna nos eixos da pista e usa a estimativa de 30 unidades em cada eixo do arco de um pivô de 90°. Confira na pista a sequência direita, frente, direita e duas células em frente, com e sem ré de alinhamento. Se uma abertura virar um falso beco, registre as quatro leituras no instante da parada para calibrar os limiares. O robô para ao repetir a mesma decisão de giro na mesma pose estimada e a telemetria representa a trajetória estimada. Labirintos com ilhas podem exigir um algoritmo com memória de paredes para chegar ao objetivo.
4. Pelo monitor serial a 115200 baud, compare `F/T/E/D` no escuro, sob sombra e sob a luz que causa a falha, com parede e com corredor aberto. Os sensores usam mediana e histerese. A parada frontal usa a primeira mediana abaixo do limiar, e a abertura exige três amostras. O piso simultâneo dos quatro canais suspende o movimento e, se persistir por oito amostras, interrompe a corrida. Se a leitura com e sem parede colapsar sob o sol em um ou mais canais, teste uma proteção óptica opaca sobre o receptor. A compensação por leitura com emissor ligado e desligado depende de controle elétrico do emissor.
5. O ensaio da corrida #75 registrou reinício por queda de tensão sob carga. Se o INA219 aparecer como `ESTIMADO` no serial, meça a alimentação sob carga e verifique o barramento I²C antes de usar a tensão da interface como diagnóstico.

Em corridas MQTT, a fila preserva cada troca de célula e direção em ordem. Uma publicação que falha mantém a primeira transição disponível para a próxima tentativa. Uma desconexão prolongada pode encher a fila. Nesse caso, o robô para e sinaliza a falha no serial. O PubSubClient publica em QoS 0, sem confirmação de recebimento pelo broker.
