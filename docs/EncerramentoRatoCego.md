# Projeto Integrador 1 — Rato Cego

**Universidade de Brasília (UnB) · Faculdade de Ciências e Tecnologias em Engenharia (FCTE)**

**Grupo 02 · Orientador: Bruno Luiz Pereira · 2026**

**Integrantes (17):** Laryssa Felix Ribeiro Lopes; Leticia da Silva Monteiro; Maria Eduarda de Jezus Guimaraes; Pedro Augusto Moretti Moreira; Thiago Alencar; Gabriel Cavalcanti Monteiro; Maria Laura; Vinícius Araújo Oliveira; Gustavo Rodrigues de Noronha; Gabriel Andrade Magioli; Rafael Silva Wasconcelos; Pedro Gustavo Nunes Silva; Heitor Santos Nobre; Henrique Brandao dos Santos; Pedro Augusto Ribeiro; Yasmim de Souza Santos; Pedro de Oliveira Calcado.

> Relatório técnico da disciplina Projeto Integrador de Engenharia 1. O conteúdo foi transposto do relatório Word e complementado com evidências visuais e um vídeo já presentes no repositório.

# SUMÁRIO

- [Resumo](#resumo)
- [Abstract](#abstract)
- [1 Introdução](#1-introducao)
- [2 Termo de Abertura do Projeto](#2-termo-de-abertura-do-projeto)
  - [2.1 Dados do projeto](#21-dados-do-projeto)
  - [2.2 Objetivos do projeto](#22-objetivos-do-projeto)
  - [2.3 Público-alvo](#23-publico-alvo)
  - [2.4 Descrição do problema](#24-descricao-do-problema)
  - [2.5 Indicadores e contexto de aplicação](#25-indicadores-e-contexto-de-aplicacao)
  - [2.6 Requisitos do produto](#26-requisitos-do-produto)
  - [2.7 Restrições e premissas](#27-restricoes-e-premissas)
- [3 Equipe de trabalho](#3-equipe-de-trabalho)
- [4 Projeto conceitual do produto](#4-projeto-conceitual-do-produto)
  - [4.1 Características gerais](#41-caracteristicas-gerais)
  - [4.2 Estrutura mecânica](#42-estrutura-mecanica)
  - [4.3 Labirinto de teste](#43-labirinto-de-teste)
  - [4.4 Descrição do hardware](#44-descricao-do-hardware)
  - [4.5 Controle e navegação](#45-controle-e-navegacao)
  - [4.6 Descrição do software](#46-descricao-do-software)
  - [4.7 Backlog e histórias de usuário](#47-backlog-e-historias-de-usuario)
  - [4.8 Integração dos subsistemas](#48-integracao-dos-subsistemas)
- [5 Orçamento](#5-orcamento)
- [6 Cronograma](#6-cronograma)
- [7 Testes de verificação e validação](#7-testes-de-verificacao-e-validacao)
  - [7.1 Estratégia geral](#71-estrategia-geral)
  - [7.2 Testes de estrutura](#72-testes-de-estrutura)
  - [7.3 Testes de hardware](#73-testes-de-hardware)
  - [7.4 Testes de energia](#74-testes-de-energia)
  - [7.5 Testes de software](#75-testes-de-software)
  - [7.6 Testes de integração](#76-testes-de-integracao)
  - [7.7 Síntese da verificação](#77-sintese-da-verificacao)
- [8 Lições aprendidas](#8-licoes-aprendidas)
- [9 Conclusão](#9-conclusao)
- [Referências](#referencias)
- [Apêndice A — Identificação das subequipes](#apendice-a--identificacao-das-subequipes)
- [Identificação da versão de entrega](#identificacao-da-versao-de-entrega)

---

# RESUMO

Este relatório apresenta o desenvolvimento do Rato Cego, um Micromouse projetado para identificar paredes, estimar sua posição e percorrer labirintos de forma autônoma. O projeto integra quatro frentes de trabalho — Estruturas, Hardware, Energia e Software — e combina um protótipo físico com um sistema de supervisão, telemetria e armazenamento de dados. O robô utiliza um chassi impresso em PLA, motores DC N20 com encoders, sensores de proximidade, microcontrolador ESP32 e bateria LiPo 2S. A aplicação de software reúne firmware embarcado, comunicação MQTT, backend em Java com Spring Boot, interface web em React e banco de dados PostgreSQL. Foram realizados testes estruturais, elétricos, de hardware, de software e de integração. Entre os resultados documentados estão a fabricação do protótipo e do labirinto modular 4 × 4, 88 testes automatizados aprovados no backend e cobertura de 84,26% das linhas. Os ensaios integrados também registraram um percurso físico de 1,97 m na corrida 45. Permaneceram pendências relacionadas à leitura física do INA219 na placa final, à autonomia após descarga avançada da bateria, à validação final de curvas sem ré e à execução física dos labirintos 8 × 4 e 12 × 4. O relatório diferencia os resultados obtidos em simulação daqueles observados com o robô físico.

Palavras-chave: Micromouse. Robótica móvel. Navegação autônoma. Telemetria. ESP32. MQTT.

# ABSTRACT

This report presents the development of Rato Cego, a Micromouse robot designed to detect walls, estimate its position and autonomously navigate through mazes. The project integrates four work areas — Structures, Hardware, Energy and Software — combining a physical prototype with a monitoring, telemetry and data-storage system. The robot uses a PLA 3D-printed chassis, N20 DC motors with encoders, proximity sensors, an ESP32 microcontroller and a 2S LiPo battery. The software platform combines embedded firmware, MQTT communication, a Java Spring Boot backend, a React web interface and a PostgreSQL database. Structural, electrical, hardware, software and integration tests were performed. Documented results include the physical prototype and a modular 4 × 4 maze, 88 successful automated backend tests and 84.26% line coverage. Integration tests also recorded a 1.97 m physical route during run 45. Remaining issues include the INA219 physical reading on the final board, battery depletion under advanced discharge, final validation of turns without reverse motion, and physical execution in the 8 × 4 and 12 × 4 mazes. The report distinguishes simulation results from observations made with the physical robot.

Keywords: Micromouse. Mobile robotics. Autonomous navigation. Telemetry. ESP32. MQTT.

# 1 INTRODUÇÃO

O Projeto Integrador de Engenharia 1 propõe a aplicação integrada de conhecimentos de diferentes áreas da engenharia na concepção, implementação e validação de um produto. Nesse contexto, o Grupo 02 desenvolveu o Rato Cego, um robô móvel autônomo da categoria Micromouse, destinado à navegação em labirintos formados por células e paredes.

O desafio não se limita à movimentação do robô. A solução exige que o protótipo reconheça obstáculos, estime o deslocamento, escolha movimentos, controle os motores, opere dentro de restrições físicas e energéticas e disponibilize informações de desempenho durante e após cada tentativa. Por esse motivo, o trabalho foi dividido em quatro subequipes: Estruturas, Hardware, Energia e Software.

Além do protótipo físico, foi desenvolvida uma plataforma de software para iniciar e interromper tentativas, receber telemetria, representar o trajeto em uma grade, apresentar indicadores e armazenar o histórico. A integração entre os subsistemas foi conduzida de forma incremental, com testes em bancada, simulação e ensaios com o robô no labirinto físico.

Este documento consolida o planejamento, as decisões de projeto, a implementação, os testes, os resultados e as limitações registradas na documentação do repositório. As informações foram organizadas com base no Termo de Abertura do Projeto, nos documentos conceituais, nos requisitos, no cronograma, no orçamento e nos relatórios de testes.

*Protótipo físico do Rato Cego durante os testes.*

# 2 TERMO DE ABERTURA DO PROJETO

## 2.1 Dados do projeto

| **Campo**                | **Descrição**                                                         |
|--------------------------|-----------------------------------------------------------------------|
| Nome do projeto          | Rato Cego — Micromouse autônomo                                       |
| Disciplina               | Projeto Integrador de Engenharia 1                                    |
| Instituição              | Universidade de Brasília — UnB                                        |
| Unidade acadêmica        | Faculdade de Ciências e Tecnologias em Engenharia — FCTE, Campus Gama |
| Data de início           | 2 de setembro de 2026                                                 |
| Data de término prevista | 4 de dezembro de 2026                                                 |
| Patrocinador             | Universidade de Brasília                                              |
| Orientador               | Bruno Luiz Pereira                                                    |
| Equipe                   | 17 integrantes, organizados em quatro subequipes                      |

## 2.2 Objetivos do projeto

O objetivo geral é desenvolver, integrar e validar um robô móvel autônomo capaz de reconhecer paredes, estimar sua localização e solucionar labirintos sem intervenção humana durante o percurso. A solução inclui o protótipo físico, os circuitos de controle e alimentação, o firmware de navegação e um ecossistema de software para monitoramento e persistência dos dados.

### 2.2.1 Objetivo específico — Specific

Entregar um protótipo físico com chassi, circuito eletrônico, motores, sensores e gerenciamento de energia, acompanhado de firmware embarcado, interface web e banco de dados. Durante a execução, o sistema deve identificar as paredes por meio dos sensores, atualizar a posição estimada, determinar os movimentos e transmitir informações de desempenho para a aplicação web.

### 2.2.2 Critérios mensuráveis — Measurable

- Respeitar o limite físico de 16,5 cm de largura e comprimento máximos, sem restrição de altura.

- Ser compatível com os labirintos 4 × 4, 8 × 4 e 12 × 4 células, considerando o padrão de célula especificado no TAP.

- Respeitar o limite de dez minutos por tentativa.

- Apresentar seis informações obrigatórias: tipo de labirinto, trajeto percorrido, consumo de bateria, velocidade média, tempo de conclusão e confirmação de desafio cumprido.

- Persistir os dados das tentativas e permitir consultas por tipo de labirinto e consultas gerais.

- Avaliar o desempenho de resolução pelo número de tentativas e pela integridade da transmissão dos dados, conforme os critérios estabelecidos no TAP.

### 2.2.3 Acordo — Agreed

O escopo e as entregas foram definidos para alinhamento entre os integrantes e os professores responsáveis. As decisões e soluções deveriam ser discutidas e submetidas à avaliação ao longo do desenvolvimento, mantendo rastreabilidade entre requisitos, histórias de usuário, implementação e testes.

### 2.2.4 Viabilidade — Realistic

A solução foi planejada considerando os materiais, o orçamento, o prazo de doze semanas e os conhecimentos técnicos disponíveis. A arquitetura priorizou componentes acessíveis e tecnologias que pudessem ser executadas localmente, com integração entre os subsistemas físicos e digitais.

### 2.2.5 Prazo — Time Bound

O período previsto para desenvolvimento, integração e validação compreendeu de 2 de setembro a 4 de dezembro de 2026. O cronograma foi dividido em etapas de iniciação, especificação, projeto conceitual, construção, implementação, integração e testes.

## 2.3 Público-alvo

O público direto é formado pelos professores e avaliadores da disciplina de Projeto Integrador de Engenharia 1 e pelos próprios integrantes da equipe, que utilizam o sistema para desenvolver, operar e avaliar o protótipo. Como público indireto, o projeto considera a comunidade acadêmica, estudantes e organizações interessadas em robótica, sistemas embarcados e competições de Micromouse.

## 2.4 Descrição do problema

O problema central consiste em fazer com que um robô compacto percorra um labirinto desconhecido sem depender de comandos humanos durante a navegação. Para isso, o sistema precisa identificar paredes e aberturas, estimar sua posição e orientação, escolher movimentos e executar deslocamentos e curvas com precisão suficiente para permanecer nos corredores.

O desafio é ampliado pelas restrições físicas e operacionais. O protótipo deve caber no limite dimensional estabelecido, evitar danos ao labirinto, utilizar uma fonte de energia recarregável e realizar tentativas dentro do tempo máximo. Além da navegação, é necessário acompanhar o desempenho por telemetria e conservar os registros para análise posterior.

A solução exige integração entre estrutura mecânica, alimentação, sensores, atuadores, processamento embarcado, comunicação sem fio e aplicação de supervisão. Uma falha em qualquer uma dessas interfaces pode afetar o comportamento do sistema completo.

## 2.5 Indicadores e contexto de aplicação

O TAP registra indicadores relacionados ao ambiente acadêmico e ao potencial de aplicação didática e competitiva do produto: aproximadamente dez equipes por semestre na disciplina de Projeto Integrador da FCTE/UnB Gama; mais de cem equipes escolares na etapa regional da Olimpíada Brasileira de Robótica no Distrito Federal em 2026; mais de 220 mil participantes nacionais na OBR em 2025; ao menos quatro equipes de robótica vinculadas à UnB; e estimativa de mais de cem competições de Micromouse por ano em âmbito mundial. Esses indicadores foram incluídos no TAP como contextualização do público potencial e do ecossistema de robótica.

> *Nota: Os números acima são os indicadores registrados no TAP do projeto. As fontes externas correspondentes estão listadas nas referências; não foram recalculados nesta versão.*

## 2.6 Requisitos do produto

O catálogo de requisitos do repositório organiza 55 requisitos funcionais (RF) e 45 requisitos não funcionais (RNF) em sete épicos. Os requisitos funcionais descrevem comportamentos e serviços do sistema; os não funcionais definem restrições e critérios de qualidade, desempenho, segurança, compatibilidade e confiabilidade.

| **Épico**                      | **Escopo**                                                                                         | **RFs**   |
|--------------------------------|----------------------------------------------------------------------------------------------------|-----------|
| 1 — Estrutura do Micromouse    | Proteção, fixação, modularidade, acomodação dos componentes e cabeamento.                          | RF1–RF8   |
| 2 — Hardware e Sensoriamento   | Aquisição de dados, processamento embarcado, acionamento de motores e transmissão sem fio.         | RF9–RF15  |
| 3 — Alimentação e Energia      | Telemetria energética, chave geral, aviso de bateria baixa e bateria removível.                    | RF16–RF19 |
| 4 — Navegação e Controle       | Detecção de paredes, localização, decisão de movimentos, navegação autônoma e registro do trajeto. | RF20–RF34 |
| 5 — Sistema Web e Telemetria   | Monitoramento, comandos de execução, indicadores, conectividade e apresentação dos dados.          | RF35–RF47 |
| 6 — Banco de Dados e Histórico | Persistência, associação entre execução e amostras e consultas históricas.                         | RF48–RF52 |
| 7 — Integração e Validação     | Capacidades complementares de integração, calibração e validação.                                  | RF53–RF55 |

A priorização utiliza a classificação MoSCoW: Must para requisitos indispensáveis; Should para requisitos importantes, sujeitos à viabilidade; e Could para funcionalidades desejáveis que não devem comprometer os itens prioritários. As histórias de usuário acompanham a organização dos sete épicos e mantêm relação de rastreabilidade com os requisitos.

## 2.7 Restrições e premissas

- Dimensões máximas de 16,5 cm × 16,5 cm para largura e comprimento do robô.

- Labirintos de referência 4 × 4, 8 × 4 e 12 × 4, com célula de 18 cm no TAP.

- Tempo máximo de dez minutos por tentativa.

- Uso de navegação embarcada, sem controle remoto contínuo do movimento.

- Operação do ambiente de software em rede local, sem dependência de serviços em nuvem ou conexão com a Internet.

- Preservação da integridade do labirinto e dos componentes durante a operação.

# 3 EQUIPE DE TRABALHO

A equipe foi organizada em quatro subequipes com responsabilidades complementares. A divisão permitiu desenvolver os subsistemas em paralelo e estabelecer interfaces de integração entre a estrutura, a eletrônica, a alimentação e a plataforma de software.

| **Subequipe** | **Integrantes**                                                                                                                         |
|---------------|-----------------------------------------------------------------------------------------------------------------------------------------|
| Software      | Laryssa Felix Ribeiro Lopes; Leticia da Silva Monteiro; Maria Eduarda de Jezus Guimaraes; Pedro Augusto Moretti Moreira; Thiago Alencar |
| Hardware      | Gabriel Cavalcanti Monteiro; Maria Laura; Vinícius Araújo Oliveira; Gustavo Rodrigues de Noronha                                        |
| Energia       | Gabriel Andrade Magioli; Rafael Silva Wasconcelos; Pedro Gustavo Nunes Silva                                                            |
| Estruturas    | Heitor Santos Nobre; Henrique Brandao dos Santos; Pedro Augusto Ribeiro; Yasmim de Souza Santos; Pedro de Oliveira Calcado              |

A subequipe de Estruturas concentrou-se no chassi, na acomodação dos componentes e na construção do labirinto modular. Hardware ficou responsável pelos sensores, motores, encoders, acionamento e firmware de baixo nível. Energia trabalhou no dimensionamento da bateria, distribuição de tensão, monitoramento e proteção. Software desenvolveu a lógica de navegação, os serviços de comunicação, o backend, a interface web e o armazenamento de dados.

A coordenação das interfaces foi essencial porque as decisões de uma subequipe afetavam as demais. Alterações na geometria do chassi, por exemplo, influenciavam o posicionamento dos sensores e a passagem de cabos; mudanças na eletrônica afetavam a alimentação e o firmware; e os contratos de telemetria precisavam ser compatíveis entre o ESP32, o broker e a aplicação web.

# 4 PROJETO CONCEITUAL DO PRODUTO

## 4.1 Características gerais

O Rato Cego é um robô móvel diferencial. Dois motores DC N20 acionam as rodas traseiras de forma independente, enquanto uma roda boba dianteira fornece o terceiro ponto de apoio. A diferença entre os comandos dos motores permite avançar, corrigir a trajetória e executar giros. Sensores de proximidade fornecem informações sobre as paredes, e encoders permitem estimar o deslocamento das rodas.

![Diagrama de blocos do Micromouse com os principais módulos do robô.](Images/BLOCK_DIAGRAM.png)

*Figura 1 — Diagrama de blocos do Micromouse, conforme documentação de hardware.*

O microcontrolador ESP32 executa o firmware embarcado. A navegação utiliza uma estratégia de seguimento de parede à direita (Right-Hand Rule), interpretando as paredes detectadas para escolher entre avançar, virar à direita, virar à esquerda ou realizar uma meia-volta em becos sem saída. A aplicação web não comanda diretamente os motores: ela seleciona o tipo de labirinto, solicita início ou interrupção e acompanha os dados publicados pelo robô.

## 4.2 Estrutura mecânica

O chassi foi concebido como uma peça única impressa em 3D, com dois níveis. Na parte inferior ficam a bateria, os motores e a roda boba; na parte superior são instalados a placa perfurada, o ESP32, o driver de motores, o sensor de corrente, o regulador e os demais elementos eletrônicos. Essa organização concentra a massa próxima ao piso, reduz o número de suportes intermediários e facilita o acesso para manutenção.

![Desenho técnico do chassi com vistas e dimensões do conjunto.](figs/estrutura/testes/chassi_desenho_tecnico.png)

*Figura 2 — Desenho técnico do chassi do Rato Cego.*

O material selecionado foi PLA, escolhido pelo custo, disponibilidade e facilidade de impressão. O chassi final documentado apresenta 131,5 mm de comprimento, 108,6 mm de largura e 78,7 mm de altura, com massa total de 223 g. A largura e o comprimento permanecem abaixo do limite de 165 mm definido no requisito dimensional.

Durante a integração, foram realizados ajustes físicos no chassi: desbaste dos cantos frontais para reduzir interferências em curvas, furos para fixação da placa perfurada e passagens para o cabeamento. Os motores foram fixados com abraçadeiras plásticas. A bateria foi posicionada na parte traseira e inferior para reduzir o centro de massa e favorecer a tração.

![Protótipo físico do Rato Cego em duas vistas durante os ensaios.](figs/estrutura/testes/prototipo_real_1.jpg)

![Segunda vista do protótipo físico montado.](figs/estrutura/testes/prototipo_real_2.jpg)

*Figura 3 — Protótipo físico integrado do Rato Cego em duas vistas.*

| **Parâmetro**      | **Valor documentado**                      |
|--------------------|--------------------------------------------|
| Material do chassi | PLA, fabricado por impressão 3D            |
| Comprimento        | 131,5 mm                                   |
| Largura            | 108,6 mm                                   |
| Altura             | 78,7 mm                                    |
| Massa do conjunto  | 223 g                                      |
| Rodas motrizes     | Duas rodas traseiras com pneus de borracha |
| Apoio dianteiro    | Roda boba esférica                         |

![Modelo CAD do conjunto montado do Rato Cego, com identificação dos componentes.](figs/estrutura/assembly_rato_cego.jpg)

*Figura 11 — Modelo CAD do conjunto do Rato Cego, disponível na documentação de estruturas.*

![Registro fotográfico do chassi impresso.](figs/estrutura/chassi.jpg)

*Figura 12 — Registro do chassi produzido para o protótipo.*

## 4.3 Labirinto de teste

Foi projetado e construído um labirinto modular 4 × 4 para ensaios físicos. A estrutura utiliza MDF de 3 mm cortado em CNC. As peças de base possuem encaixes para posicionar as paredes, permitindo reorganizar a configuração do percurso. O passo nominal entre centros de células é de 180 mm; o corredor interno possui aproximadamente 168 mm, com paredes de 12 mm de espessura e 50 mm de altura. A dimensão externa montada é de aproximadamente 732 mm × 732 mm.

![Projeto do labirinto 4 por 4 com vistas e dimensões gerais.](figs/estrutura/labirinto_4x4.jpg)

*Figura 13 — Desenho conceitual do labirinto 4 × 4.*

![Modelo isométrico do labirinto modular 4 por 4.](figs/estrutura/testes/labirinto_isometrica.jpg)

![Labirinto físico montado para os testes.](figs/estrutura/testes/labirinto_real.jpg)

*Figura 4 — Representação isométrica e registro fotográfico do labirinto modular.*

A documentação de integração registra uma diferença entre a geometria da pista física, com passo de 180 mm, e a parametrização lógica de odometria, que utiliza célula de 165 mm. O firmware recebeu calibração de escala para compensar essa diferença. Essa distinção deve ser considerada na interpretação dos resultados e na reprodução dos ensaios.

## 4.4 Descrição do hardware

### 4.4.1 Microcontrolador

O processamento embarcado é realizado por um ESP32 da família ESP-WROOM-32. O módulo recebe os sinais dos sensores, processa as informações dos encoders, executa a lógica de navegação, controla os motores e mantém a comunicação sem fio. A documentação de integração descreve a organização em dois núcleos: tarefas de comunicação/telemetria e tarefas de navegação/odometria.

### 4.4.2 Sensores de proximidade

O conjunto documentado utiliza módulos infravermelhos FC-51 que foram modificados de maneira a identificar a presença de paredes. As leituras são realizadas por entradas analógicas do ESP32 e comparadas com um limiar de referência. O firmware considera os estados de parede à esquerda, à frente e à direita para decidir os movimentos. A documentação descreve quatro posições de sensoriamento no protótipo, incluindo uma orientação traseira usada para apoiar a inversão da frente lógica em becos sem saída, porém o sensor traseiro não foi utilizado na versão final do robô por acabar não sendo tão conveniente quanto achávamos que seria.

A limiarização simplifica a leitura em estados booleanos de parede presente ou ausente. O limiar inicial registrado nos testes de hardware é 1500 em uma escala ADC nominal de 0 a 4095. Esse método depende da calibração no ambiente de operação e não elimina, por si só, oscilações próximas ao limiar.

![Esquemático eletrônico do Micromouse com ESP32, driver L298N, sensores infravermelhos, encoders e INA219.](Images/MICRO_MOUSE_SCHEMATIC_1.png)

*Figura 5 — Esquemático eletrônico do Micromouse com ESP32, sensores, encoders e driver L298N, conforme arquivo do repositório.*

### 4.4.3 Motores, encoders e driver

A locomoção utiliza dois motores DC N20 com encoders incrementais de quadratura. Os sinais dos encoders são lidos pelo ESP32 por interrupções e utilizados para estimar deslocamento e corrigir diferenças entre as rodas. O acionamento é feito por uma ponte H com modulação PWM, permitindo controlar sentido e velocidade.

Houve uma evolução no projeto do módulo da ponte H. Inicialmente, foi planejada a utilização do módulo L298N. Entretanto, devido à sua capacidade limitada de fornecimento de corrente para atender aos requisitos do projeto, optou-se por substituí-lo pelo módulo ponte H Mini MX1508. Além disso, a alimentação da ESP32 passou a ser realizada por meio de um regulador de tensão LM7805, garantindo uma alimentação adequada para o microcontrolador.

### 4.4.4 Desenvolvimento em placa perfurada

Toda a parte eletrônica do projeto foi montada em uma placa perfurada, na qual foram soldados conectores do tipo barra de pinos para permitir o encaixe e a substituição de determinados componentes, enquanto outros foram soldados diretamente à placa. Para estabelecer as conexões elétricas entre os componentes, foram utilizadas tanto trilhas de solda quanto jumpers, garantindo a interligação dos circuitos conforme as necessidades do projeto, como ilustrado na imagem a seguir.

<img width="4080" height="3060" alt="placa1" src="https://github.com/user-attachments/assets/782374e6-c7b7-4791-8336-6239513249fa" />

### 4.4.5 Problemas com os sensores
Como mencionado anteriormente, os sensores inicialmente utilizados no projeto foram os FC-51. Após uma modificação no circuito receptor, foi possível realizar leituras analógicas, permitindo estimar a distância entre o robô e as paredes do labirinto. Entretanto, esses sensores não possuem um filtro adequado para interferências externas de radiação infravermelha, o que os tornava bastante suscetíveis a variações nas condições de iluminação do ambiente. Essa característica representou um dos principais problemas enfrentados durante o desenvolvimento do projeto, comprometendo a confiabilidade das leituras.

Diante dessa limitação, foi desenvolvida uma nova placa utilizando sensores VL53L0X, com o objetivo de obter medições de distância mais confiáveis. Contudo, devido às limitações de tempo, não foi possível concluir a implementação e a validação do firmware necessário para utilizar a nova placa antes da competição. Por esse motivo, optou-se por manter a placa original, equipada com os sensores FC-51, como solução principal para a competição, deixando a nova placa como uma alternativa caso o firmware dos VL53L0X fosse implementado e testado a tempo. Como isso não ocorreu, o robô competiu utilizando a configuração original.

A placa desenvolvida posteriormente pode ser observado a seguir.

<img width="4080" height="3060" alt="placa2" src="https://github.com/user-attachments/assets/af746fdc-47ba-4d80-9f8c-24299db4d881" />


### 4.4.6 Desenvolvimento de PCB

Paralelamente à montagem do circuito em placa perfurada, foi iniciado o desenvolvimento de uma PCB (Placa de Circuito Impresso) própria para o robô, com o objetivo de integrar os componentes eletrônicos em uma única placa, proporcionando uma montagem mais organizada e compacta. O projeto foi elaborado utilizando o software KiCad 10.0.

Entretanto, devido ao prazo reduzido e aos problemas enfrentados com os sensores, não foi possível concluir o desenvolvimento e a fabricação da placa antes da competição. Dessa forma, o projeto permaneceu em fase de desenvolvimento, podendo ser visualizado na imagem a seguir.

<img width="1917" height="987" alt="placa3" src="https://github.com/user-attachments/assets/8a98a95e-1641-4a5c-b151-f8713451db80" />


## 4.5 Sistema de alimentação
### 4.5.1 Estimativa de consumo

A energia consumida por cada grupo de componentes foi calculada a partir da tensão de operação, da corrente média por unidade e do tempo de uso:

$$
E_i = n_i V_i I_i t_i
$$

Nessa expressão, $n_i$ é a quantidade de componentes do grupo. Os dados adotados e os resultados estão reunidos na tabela a seguir.

**Tabela 1 — Consumo energético estimado para 1800 s de operação.**

| Componente | Quantidade | Tensão (V) | Corrente por unidade (mA) | Tempo (s) | Energia (J) | Energia (Wh) |
|:--|--:|--:|--:|--:|--:|--:|
| Motores DC N20 | 2 | 6,0 | 300 | 1800 | 6480,00 | 1,80000 |
| Ponte H L298N | 1 | 5,0 | 40 | 1800 | 360,00 | 0,10000 |
| Sensores IR | 3 | 3,3 | 20 | 1800 | 356,40 | 0,09900 |
| ESP32 | 1 | 3,3 | 100 | 1800 | 594,00 | 0,16500 |
| INA219 | 1 | 3,3 | 1 | 1800 | 5,94 | 0,00165 |
| **Total** | | | | | **7796,34** | **2,16565** |

O consumo estimado por lançamento é de **7796,34 J**, equivalentes a **2,16565 Wh**. Os motores respondem pela maior parte dessa demanda. Com uma margem de dimensionamento de 20%, a energia requerida passa a:

$$
E_{\mathrm{dim}}
= 1{,}20 E_{\mathrm{total}}
= 2{,}599\ \mathrm{Wh}
$$

## 4.5.2 Fonte de alimentação

A fonte selecionada é uma bateria LiPo 2S de 800 mAh. Com tensão nominal de 7,4 V, ela armazena 5,92 Wh. O projeto limita a utilização a 80% da capacidade, preservando uma parcela da carga para evitar descarga excessiva da bateria. Nessas condições, a energia considerada disponível é:

$$
E_{\mathrm{disp}}
= 0{,}80(5{,}92)
= 4{,}736\ \mathrm{Wh}
$$

Esse valor supera os **2,599 Wh** estabelecidos para o lançamento.

## 4.5.3 Circuito de alimentação

A bateria alimenta o barramento principal através do INA219 e da chave geral. Instalado em série com o positivo da bateria, o INA219 mede a corrente fornecida ao conjunto. A ponte H recebe energia desse barramento e aciona os dois motores conforme os sinais enviados pelo ESP32. O regulador de 5 V presente no módulo L298N alimenta o pino VIN da placa ESP32; a linha de 3,3 V da placa alimenta os sensores IR, o INA219 e os encoders.

A distribuição separa os caminhos de corrente dos motores das linhas de alimentação e sinal dos sensores, mantendo o terra comum necessário às medições e ao controle. Capacitores nos barramentos de alimentação e próximos aos circuitos integrados reduzem as variações de tensão e a propagação do ruído produzido durante a comutação dos motores. A chave geral permite desligar o robô sem remover a bateria.


A fonte de energia é uma bateria LiPo 2S de 800 mAh, com tensão nominal de 7,4 V e tensão máxima de 8,4 V. O projeto prevê um regulador LM7805 para fornecer 5 V ao pino VIN do ESP32, além de capacitores de desacoplamento para reduzir oscilações e ruídos associados ao acionamento dos motores.

O dimensionamento energético estima 2,16565 Wh por 30 minutos de operação e aplica margem de 20%, resultando em 2,599 Wh. A bateria nominalmente armazena 5,92 Wh; considerando o limite de utilização de 80%, a energia disponível de referência é 4,736 Wh.

## 4.6 Controle e navegação

O firmware implementa uma estratégia de seguimento de parede à direita. A cada ciclo, o sistema interpreta o padrão de paredes detectadas e seleciona uma ação. Quando a frente está livre e a parede direita é identificada, o robô avança. Em configurações de cruzamento, pode executar uma curva de 90° sem ré; em cantos fechados, pode realizar a curva com ré; em becos sem saída, executa giro de 180°.

O deslocamento é estimado pelos encoders. A diferença entre as contagens das rodas é utilizada para corrigir o alinhamento durante o movimento retilíneo. O firmware registra a posição em uma grade, orientação e distância estimada. O arquivo de odometria define uma célula lógica de 165 mm e documenta a conversão das unidades de encoder para distância real. Ajustes adicionais foram feitos para consolidar trechos retos e reduzir erros acumulados ao cruzar fronteiras entre células.

A lógica de navegação embarcada é independente da interface web. A aplicação supervisora não determina cada movimento; ela solicita o início ou a interrupção e recebe os eventos e amostras produzidos pelo robô.

## 4.7 Descrição do software

### 4.7.1 Arquitetura geral

A solução de software é composta por quatro blocos principais: firmware embarcado no ESP32, broker Eclipse Mosquitto, backend Java/Spring Boot e frontend React/Vite. O PostgreSQL armazena tentativas e amostras de telemetria. Os serviços do backend, o banco e o broker são executados localmente por Docker Compose; o frontend é iniciado separadamente durante o desenvolvimento. A arquitetura não depende de serviços em nuvem.

O firmware publica eventos e amostras pelo protocolo MQTT. O backend recebe os dados, valida o conteúdo, atualiza o estado da tentativa, persiste as informações e publica atualizações para o frontend por STOMP sobre WebSocket. As operações de início, interrupção e consulta histórica são solicitadas pelo frontend por meio de API REST.

![Diagrama de componentes da plataforma de software.](figs/diagrama_componentes_software.svg)

![Diagrama de atividades da plataforma de software.](figs/diagrama_atividades_software.svg)

*Figura 6 — Diagramas de componentes e de atividades da plataforma de software.*

### 4.7.2 Comunicação entre os componentes

| **Origem e destino**    | **Protocolo**         | **Responsabilidade**                                                                  |
|-------------------------|-----------------------|---------------------------------------------------------------------------------------|
| Navegador → frontend    | HTTP                  | Carregamento da aplicação web.                                                        |
| Frontend → backend      | REST/HTTP             | Iniciar, interromper e consultar execuções.                                           |
| Backend ↔ frontend      | STOMP sobre WebSocket | Enviar estados e telemetria em tempo real.                                            |
| Backend → broker → robô | MQTT                  | Enviar os comandos \`run.start\` e \`run.interrupt\`.                                 |
| Robô → broker → backend | MQTT                  | Enviar \`run.started\`, \`telemetry.sample\`, \`run.finished\` e \`run.interrupted\`. |
| Backend ↔ PostgreSQL    | JPA/SQL               | Persistir e consultar execuções e amostras.                                           |

### 4.7.3 Backend

O backend foi desenvolvido em Java 21 com Spring Boot 4.1.1. Sua organização separa controllers, serviços, modelos, DTOs, repositórios, mapeadores e adaptadores de comunicação. O \`RunController\` recebe solicitações REST; \`RunLifecycleService\` coordena o ciclo de vida das tentativas; \`TelemetryService\` valida e processa as amostras; \`RunQueryService\` atende às consultas; os adaptadores MQTT recebem e publicam mensagens; e o adaptador WebSocket distribui atualizações para a interface.

O ciclo de execução utiliza estados explícitos: \`START_REQUESTED\`, \`IN_PROGRESS\`, \`INTERRUPT_REQUESTED\`, \`COMPLETED\`, \`FAILED\` e \`INTERRUPTED\`. A tentativa só passa a \`IN_PROGRESS\` após confirmação \`run.started\`. A interrupção só é considerada concluída após \`run.interrupted\`. Eventos tardios ou duplicados não devem reabrir estados terminais.

O backend aplica timeout de início e interrupção e solicita encerramento automático ao atingir dez minutos. As amostras são validadas quanto ao identificador da execução, estado, sequência e posição dentro das dimensões confirmadas. A carga consumida é estimada pela integração da corrente ao longo do tempo; a energia, pela integração da potência; e a velocidade média, pela distância acumulada dividida pelo tempo.

### 4.7.4 Frontend

A interface foi desenvolvida com React, TypeScript e Vite. A aplicação possui quatro áreas funcionais: monitoramento em tempo real, consulta geral, consulta por labirinto e detalhe da execução. A tela de monitoramento apresenta a grade e o trajeto, métricas, condição de conexão e controles de preparação, início e interrupção. As telas de consulta permitem localizar execuções e analisar os dados armazenados.

A interface pode representar grades configuráveis de 1 × 1 até 18 × 18, embora os desafios do TAP sejam 4 × 4, 8 × 4 e 12 × 4. A validação funcional documentada verificou o monitor em resoluções de 1440 × 1000 e 390 × 844 pixels, sem transbordamento horizontal no cenário móvel ensaiado.

![Tela de monitoramento em tempo real.](figs/pagina-de-monitoramento.png)

![Tela de consulta geral das execuções.](figs/pagina-de-consulta-geral.png)

![Tela de consulta por labirinto.](figs/pagina-de-consulta-por-labirinto.png)

![Tela de detalhe de uma execução.](figs/pagina-de-detalhe-por-execucao.png)

*Figura 7 — Telas da aplicação web: monitoramento, consulta geral, consulta por labirinto e detalhe da execução.*

### 4.7.5 Banco de dados

O PostgreSQL foi escolhido como banco relacional local. O modelo persistido possui duas entidades centrais: \`Run\`, que representa uma tentativa, e \`TelemetrySample\`, que representa uma amostra recebida durante a tentativa. Uma execução pode possuir zero ou muitas amostras; cada amostra pertence a uma execução.

A entidade \`Run\` registra identificador, estado, horários, dimensões do labirinto, resultado, distância, velocidade média, carga e energia consumidas e estado da bateria. \`TelemetrySample\` registra sequência, instante, posição, orientação, distância, velocidade, tensão, corrente e potência. Restrições de unicidade para sequência por execução e identificador do evento ajudam a evitar duplicidade. O tipo de labirinto é representado por enum e as dimensões são armazenadas na execução.

![Diagrama de implantação da plataforma.](figs/software_dados/implantacao.svg)

![Modelo entidade-relacionamento do banco de dados.](figs/software_dados/der.svg)

*Figura 8 — Diagramas de implantação e do modelo de dados da plataforma de software.*

### 4.7.6 Protótipos e páginas

![Protótipo de baixa fidelidade das telas de monitoramento e consulta.](figs/prototipo-de-baixa-fidelidade.png)

*Figura 14 — Protótipo de baixa fidelidade utilizado na definição da interface.*

Antes da implementação visual, foi elaborado um protótipo de baixa fidelidade para validar a organização das informações e a navegação entre páginas. O protótipo funcional foi então implementado com quatro páginas: Monitoramento em Tempo Real, Consulta Geral, Consulta por Labirinto e Detalhe da Execução.

## 4.8 Backlog e histórias de usuário

O backlog foi organizado em 55 histórias de usuário correspondentes aos 55 requisitos funcionais, distribuídas pelos sete épicos. Essa relação 1:1 foi adotada para facilitar a rastreabilidade nesta versão do projeto. Os critérios de aceitação e o acompanhamento das histórias são mantidos nas issues do GitHub Projects.

| **Épico**                  | **Histórias de usuário** | **Quantidade** |
|----------------------------|--------------------------|----------------|
| Estrutura do Micromouse    | HU01–HU08                | 8              |
| Hardware e Sensoriamento   | HU09–HU15                | 7              |
| Alimentação e Energia      | HU16–HU19                | 4              |
| Navegação e Controle       | HU20–HU34                | 15             |
| Sistema Web e Telemetria   | HU35–HU47                | 13             |
| Banco de Dados e Histórico | HU48–HU52                | 5              |
| Integração e Validação     | HU53–HU55                | 3              |
| Total                      | HU01–HU55                | 55             |

## 4.9 Integração dos subsistemas

A integração ocorreu por interfaces mecânicas, elétricas, de firmware e de comunicação. A estrutura acomodou a bateria, os motores e a placa eletrônica; o sistema de energia forneceu o barramento principal e a alimentação lógica; o ESP32 integrou sensores, encoders e atuadores; e a aplicação de software recebeu os eventos e amostras para exibição e persistência.

No caminho de dados, o robô envia telemetria ao broker MQTT; o backend consome as mensagens e grava os registros; em seguida, as atualizações são encaminhadas por WebSocket ao frontend. No caminho de comando, a interface solicita início ou interrupção pela API REST, o backend publica o comando MQTT e o robô responde com a confirmação correspondente.

# 5 ORÇAMENTO

O orçamento atualizado do repositório discrimina mão de obra estimada, serviços e materiais. A mão de obra foi estimada em 1.020 horas a R\$ 5,99 por hora, totalizando R\$ 6.116,85. O valor considera uma estimativa de custo público de formação por hora, conforme a justificativa apresentada no documento de orçamento.

| **Item**                          | **Quantidade** | **Previsto (R\$)** | **Realizado (R\$)** |
|-----------------------------------|----------------|--------------------|---------------------|
| Mão de obra (1.020 h)             | 1.020 h        | 6.116,85           | Não informado       |
| Impressão 3D                      | 1              | 30,00              | Não informado       |
| Motores DC com encoder — 750 rpm  | 2              | 132,54             | 132,54              |
| Rodas 3 mm e eixo D               | 1 par          | 30,89              | 30,89               |
| Kit de sensores infravermelhos    | 1              | 18,38              | 18,38               |
| Esfera deslizante                 | 1              | 25,89              | 25,89               |
| Driver L298N                      | 1              | 16,78              | 16,78               |
| ESP32                             | 3              | 99,30              | 99,30               |
| Bateria LiPo Tattu 800 mAh 7,4 V  | 1              | 81,00              | 81,00               |
| INA219                            | 1              | 10,79              | 10,79               |
| Chapas de MDF                     | 2              | 59,80              | Não informado       |
| Total serviços + equipamentos     | —              | 505,37             | 415,57              |
| Total geral incluindo mão de obra | —              | 7.127,59           | Não informado       |

O documento de orçamento registra R\$ 415,57 como total realizado de serviços e equipamentos. Os campos sem valor realizado foram mantidos como não informados, sem estimar pagamentos ou custos que não constam na documentação.

> *Nota: O TAP inicial contém uma estimativa preliminar diferente (R\$ 428,00). Para a consolidação financeira deste relatório foi utilizado o arquivo atualizado \`Orçamento.md\`, que discrimina os itens e valores previstos e realizados.*

# 6 CRONOGRAMA

O cronograma foi organizado em quatro sprints de execução, precedidos por iniciação e especificação. Os marcos principais acompanharam a evolução do protótipo desde o planejamento até a apresentação dos testes.

| **Marco**                | **Data prevista** | **Critério de entrega**                                                                       |
|--------------------------|-------------------|-----------------------------------------------------------------------------------------------|
| M0 — Planejamento        | 30/09/2026        | Cronograma, orçamento e roadmap aprovados; histórias atribuídas.                              |
| M1 — Bancada             | 07/10/2026        | Sensores, motores e energia validados em bancada; chassi v1; software integrado ao simulador. |
| M2 — Movimento e comando | 14/10/2026        | Movimentação e curvas; início, interrupção e telemetria pela aplicação web.                   |
| M3 — Congelamento        | 21/10/2026        | Conclusão das histórias Must e início da etapa de correções e testes.                         |
| M4 — Entrega de testes   | 26/10/2026        | Apresentação dos testes de estrutura, energia, hardware e software.                           |

| **Sprint** | **Período**        |
|------------|--------------------|
| S1         | 30/09 a 06/10/2026 |
| S2         | 07/10 a 13/10/2026 |
| S3         | 14/10 a 20/10/2026 |
| S4         | 21/10 a 25/10/2026 |

Após os marcos planejados, a documentação de integração registra atividades entre outubro e novembro, com consolidação dos testes até 24 de novembro e previsão de validação presencial final até 4 de dezembro de 2026. A matriz de integração apresenta 16 atividades, com resultados aprovados, parciais ou ainda não iniciados.

Como o cronograma detalhado contém campos de status que não foram atualizados de forma consistente com o relatório de integração, a avaliação do realizado neste documento prioriza os resultados mais recentes descritos em \`Testes de integração.md\`, sem tratar percentuais antigos do cronograma como indicadores finais.

| **Atividade de integração**                     | **Situação registrada**                                                           |
|-------------------------------------------------|-----------------------------------------------------------------------------------|
| Integração mecânica do chassi e labirinto 4 × 4 | Aprovada internamente; aprovação do orientador pendente.                          |
| Alimentação LiPo 2S e regulação                 | Aprovada nos ensaios iniciais; brownout observado com bateria muito descarregada. |
| Leitura do INA219 na placa final                | Parcial; I²C sem ACK na placa soldada, com fallback por estimativa.               |
| Motores, encoders e sensores                    | Validados em bancada e integrados aos ensaios físicos.                            |
| Firmware dual-core e telemetria                 | Parcial; publicação periódica documentada em 4 Hz, abaixo dos 10 Hz do RNF38.     |
| Backend, MQTT, PostgreSQL e frontend            | Fluxo validado em testes automatizados e corridas registradas.                    |
| Odometria e trajeto físico                      | Corrida 45 registrou percurso de 1,97 m.                                          |
| Curvas de 90° sem ré e percurso completo 4 × 4  | Parcial; ajuste implementado e validação física final pendente.                   |
| Execução física 8 × 4 e 12 × 4                  | Não realizada; suporte lógico/simulador disponível.                               |
| Validação final com orientador                  | Pendente na documentação de integração.                                           |

# 7 TESTES DE VERIFICAÇÃO E VALIDAÇÃO

## 7.1 Estratégia geral

A verificação foi dividida por subsistema e complementada por testes de integração. Foram conduzidos ensaios estruturais, testes de sensores e atuadores, avaliações de alimentação, testes automatizados do backend, verificações funcionais da interface e corridas com o protótipo físico. A distinção entre teste simulado, teste de bancada e teste físico é mantida para evitar extrapolar os resultados.

## 7.2 Testes de estrutura

Os testes de estrutura documentam o chassi impresso em PLA, os ajustes geométricos realizados na peça, a fixação dos componentes, a montagem dos motores e da roda boba e a construção do labirinto modular em MDF. O conjunto montado apresentou 131,5 mm × 108,6 mm × 78,7 mm e massa de 223 g. Assim, as dimensões de comprimento e largura ficaram abaixo do limite de 165 mm.

A equipe realizou cortes nos cantos dianteiros para liberar espaço durante curvas, furos para fixar a placa eletrônica e passagens para os cabos. O labirinto de testes 4 × 4 foi construído com peças encaixáveis, permitindo modificar o posicionamento das paredes.

![Vista superior do labirinto modular 4 por 4.](figs/estrutura/testes/labirinto_vista_superior.jpg)

![Peça de piso do labirinto com encaixes para as paredes.](figs/estrutura/testes/labirinto_peca_chao.jpg)

*Figura 9 — Registros técnicos das peças e da configuração do labirinto utilizados nos testes estruturais.*

## 7.3 Testes de hardware

Os testes de hardware verificaram o funcionamento do ESP32, a aquisição dos sensores infravermelhos, a contagem dos encoders, o acionamento dos motores, a modulação PWM e as interfaces de comunicação. A programação e depuração foram realizadas com Arduino IDE 2.x e ESP32 Arduino Core v3.x, utilizando comunicação serial a 115200 bps.

As leituras analógicas dos sensores foram realizadas pelo ADC do ESP32. Os encoders foram conectados a entradas com interrupção e utilizados para calcular deslocamento e corrigir diferenças entre as rodas. Os motores foram testados nos sentidos direto e reverso, com parada por PWM zero. A modulação PWM documentada utiliza frequência de 20 kHz e resolução de 8 bits.

Os testes também verificaram a comunicação UART, I²C e Wi-Fi. O INA219 funcionou em bancada pela interface I²C a 100 kHz, e o firmware de teste disponibilizou dados por HTTP. Para o modo operacional, a integração com o backend utiliza MQTT.

### Registro audiovisual dos testes de hardware

O repositório contém um vídeo de bancada com duração aproximada de 39,6 segundos, registrado em 12/10/2026. O arquivo mostra a montagem eletrônica com o ESP32, módulo sensor infravermelho e motor. O vídeo é incluído diretamente a partir do arquivo original, sem edição ou geração de cenas.

<video controls preload="metadata" width="480" style="max-width: 100%;">
  <source src="Images/VID-20261012-WA0002.mp4" type="video/mp4">
  Seu navegador não oferece suporte à reprodução de vídeo. [Abrir o vídeo original](Images/VID-20261012-WA0002.mp4).
</video>

*Vídeo 1 — Registro de bancada presente em `docs/Images/VID-20261012-WA0002.mp4` (39,6 s).*

## 7.4 Testes de energia

A avaliação de consumo considerou 30 minutos de operação e 181 amostras simuladas de corrente, registradas em intervalos de dez segundos. A corrente média calculada foi de 937,3 mA e o consumo acumulado foi de 468,7 mAh, equivalente a 58,6% da capacidade nominal de 800 mAh. O cálculo foi realizado pela integração da corrente pelo método dos trapézios.

| **Parâmetro**                 | **Resultado** |
|-------------------------------|---------------|
| Duração avaliada              | 30 minutos    |
| Corrente média                | 937,3 mA      |
| Consumo acumulado             | 468,7 mAh     |
| Capacidade nominal da bateria | 800 mAh       |
| Parcela consumida             | 58,6%         |

O resultado ficou abaixo da capacidade nominal no cenário considerado, mas o próprio documento de teste ressalta que a autonomia precisa ser confirmada por medição em funcionamento, pois a carga dos motores no labirinto pode ser diferente da condição simulada. Na integração física, a descarga avançada da bateria provocou queda de tensão e reinicialização do ESP32 na corrida 75.

## 7.5 Testes de software

Os testes de software foram realizados em ambiente local com PostgreSQL e Eclipse Mosquitto em contêineres Docker, backend Java 21/Spring Boot 4.1.1 e frontend React/TypeScript servido pelo Vite. Para exercitar o fluxo de telemetria, foi utilizado um simulador em Python que publicava posições e medições simuladas por MQTT.

A execução \`./mvnw verify\` terminou com BUILD SUCCESS: foram executados 88 testes em 21 classes, sem falhas, erros ou testes ignorados. A cobertura medida pelo JaCoCo foi de 84,26% das linhas, 85,97% das instruções, 70,86% dos desvios condicionais, 89,66% dos métodos e 91,84% das classes. O resultado superou o mínimo configurado de 80% de cobertura de linhas.

| **Métrica**          | **Cobertos / total** | **Cobertura** |
|----------------------|----------------------|---------------|
| Linhas               | 514 / 610            | 84,26%        |
| Instruções           | 2.561 / 2.979        | 85,97%        |
| Desvios condicionais | 124 / 175            | 70,86%        |
| Métodos              | 130 / 145            | 89,66%        |
| Classes              | 45 / 49              | 91,84%        |

![Relatório gráfico de cobertura do backend gerado pelos testes automatizados.](figs/testes_software/cobertura-backend.png)

*Figura 15 — Evidência da cobertura de testes do backend.*

Os testes automatizados cobriram o ciclo de execução, telemetria, consultas, controllers REST, adaptadores MQTT, fluxo MQTT–WebSocket, heartbeat, transações, validação dos contratos, mapeadores, modelos e parser. A classe \`RunStatus\` atingiu 100% das linhas e dos desvios condicionais contabilizados.

Na verificação funcional, a equipe observou a seleção do labirinto, o início de tentativas, o acompanhamento do trajeto, a interrupção, a consulta geral, a consulta por labirinto e o detalhe de uma execução. A tentativa simulada 4 × 4 identificada como \#1 foi concluída com distância de 2,70 m, velocidade média de 0,50 m/s, duração de 5,401 s e consumo de 0,53 mAh. Esses valores pertencem ao simulador e não representam medições do robô físico.

A tentativa simulada 12 × 4 identificada como \#2 foi interrompida e manteve dados parciais. Também foi verificada a perda e o restabelecimento da conexão WebSocket no navegador. Após a reconexão, a interface distinguiu a conexão restabelecida da ausência de novas amostras, mas permaneceu uma mensagem \`Failed to fetch\` que foi registrada como pendência. Não foram desenvolvidos testes automatizados de componentes do frontend nem uma suíte E2E.

![Monitoramento com execução em andamento.](figs/testes_software/monitoramento-em-execucao.png)

![Monitoramento após interrupção da tentativa.](figs/testes_software/monitoramento-interrompido.png)

![Consulta geral utilizada nos testes funcionais.](figs/testes_software/consulta-geral.png)

![Detalhe de execução utilizado nos testes funcionais.](figs/testes_software/detalhe-execucao.png)

*Figura 10 — Evidências dos testes da interface: monitoramento, interrupção, consulta geral e detalhe da execução.*

![Estado inicial do monitoramento antes de iniciar uma tentativa.](figs/testes_software/monitoramento-inicial.png)

![Monitoramento em visualização adaptada para celular.](figs/testes_software/monitoramento-celular.png)

![Tela de monitoramento durante uma indisponibilidade de conexão.](figs/testes_software/conexao-indisponivel.png)

![Tela após o restabelecimento da conexão.](figs/testes_software/conexao-restabelecida.png)

*Figura 16 — Estados adicionais documentados nos testes de interface e conectividade.*



## 7.6 Testes de integração

Os testes integrados envolveram o chassi, a alimentação, os motores, os encoders, os sensores, o firmware, o broker MQTT, o backend, o banco de dados e o frontend. A documentação registra 79 corridas de integração e descreve ajustes realizados a partir dos resultados observados.

Na corrida 45, o robô percorreu um trajeto em zigue-zague no labirinto físico 4 × 4, com sequência de posições (3,3) → (3,0) → (2,0) → (2,3) → (1,3) → (1,0), totalizando 1,97 m rastreados na interface. O resultado demonstra integração entre deslocamento físico, odometria e representação do trajeto, mas não equivale à conclusão integral do desafio.

A documentação de integração registra publicação periódica de telemetria em 4 Hz (intervalo de 250 ms), enquanto o RNF38 estabelece 10 Hz (100 ms). O firmware também envia atualizações imediatas em alterações de pose. A diferença foi mantida como não conformidade/pendência de avaliação, e não apresentada como atendimento integral ao requisito.

Na corrida 75, após uma sequência de tentativas sem recarga externa, a queda de tensão sob pico de corrente durante uma curva levou a saída do LM7805 abaixo do nível necessário para o ESP32, provocando brownout e reinicialização. O diagnóstico indica a necessidade de recarregar a bateria antes de continuar os ensaios e de reavaliar a alimentação sob carga.

| **Ensaio integrado**      | **Resultado documentado**                                                  | **Situação**                                             |
|---------------------------|----------------------------------------------------------------------------|----------------------------------------------------------|
| Chassi e labirinto físico | Protótipo de 131,5 × 108,6 × 78,7 mm; labirinto modular 4 × 4.             | Aprovado internamente; avaliação do orientador pendente. |
| INA219 na placa final     | Leitura validada em bancada; placa soldada não retornou ACK no I²C.        | Parcial; fallback por estimativa.                        |
| Motores e encoders        | Acionamento reversível e contagem HalfQuad validados.                      | Validado nos ensaios descritos.                          |
| Sensores IR               | Leituras e detecção de paredes validadas em bancada e usadas nas corridas. | Validado com calibração de limiar.                       |
| Backend e frontend        | 88 testes automatizados; fluxo de telemetria e consultas verificados.      | Validado no ambiente de software.                        |
| Odometria física          | Corrida \#45 registrou 1,97 m e sequência de células.                      | Validação parcial.                                       |
| Curva de 90° sem ré       | Ajuste de pivô de 30 unidades implementado; ensaio físico final pendente.  | Parcial.                                                 |
| Labirintos 8 × 4 e 12 × 4 | Grades e simulador disponíveis; execução com robô físico não realizada.    | Não validado fisicamente.                                |

A integração evidenciou que a plataforma de software e o protótipo físico avançaram em ritmos diferentes. A aplicação e o backend foram amplamente exercitados com simulador e testes automatizados, enquanto a validação física integral permaneceu limitada pela calibração, pela alimentação e pela necessidade de repetir ensaios após recarga.

## 7.7 Síntese da verificação

Os resultados sustentam a validação de diversos componentes e fluxos: construção estrutural, acionamento dos motores, aquisição dos sensores, contagem dos encoders, persistência e consulta dos dados, monitoramento web e parte da navegação física. Entretanto, a documentação não comprova a conclusão autônoma dos três labirintos em condições físicas, nem o atendimento integral de todos os requisitos não funcionais. Essas limitações são explicitadas nas seções seguintes.

# 8 LIÇÕES APRENDIDAS

## 8.1 Análise SWOT

| **Forças**                                                                                                                                                       | **Fraquezas**                                                                                                                                                                    |
|------------------------------------------------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Integração multidisciplinar; protótipo físico construído; arquitetura local completa; 88 testes automatizados aprovados; documentação técnica e rastreabilidade. | Sensor escolhido; Pendências na leitura física do INA219; autonomia sob descarga avançada; diferença entre 4 Hz e 10 Hz; validação física incompleta dos labirintos maiores e de algumas manobras. |

| **Oportunidades**                                                                                                                                                       | **Ameaças**                                                                                                                                                        |
|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Evoluir o protótipo para competições e demonstrações didáticas; ampliar a pista modular; melhorar calibração e coleta de dados; reutilizar a arquitetura de telemetria. | Limitações de prazo e orçamento; falhas de alimentação em picos de corrente; divergências entre documentos de versões distintas; dependência de calibração física. |

## 8.2 Planejado x realizado

| **Item**  | **Planejado**                                                                       | **Realizado / situação registrada**                                                                                                                              |
|-----------|-------------------------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Objetivos | Robô autônomo para 4 × 4, 8 × 4 e 12 × 4, com telemetria e histórico.               | Protótipo, navegação e telemetria implementados em diferentes níveis; corrida física \#45 registrou 1,97 m; conclusão integral dos três desafios não comprovada. |
| Prazos    | Desenvolvimento e validação até 04/12/2026.                                         | Documentação consolidada; validação final com orientador e alguns ensaios ainda constavam como pendentes no relatório de integração.                             |
| Orçamento | R\$ 505,37 em serviços e equipamentos; R\$ 7.127,59 incluindo mão de obra estimada. | R\$ 415,57 registrados como realizados em serviços e equipamentos; mão de obra realizada não informada.                                                          |
| Escopo    | Integração de estrutura, hardware, energia e software.                              | Quatro frentes desenvolvidas; plataforma web e backend validados; integração física parcial em alguns requisitos.                                                |

## 8.3 Pontos fortes

- Divisão do trabalho em quatro subequipes com responsabilidades identificadas.

- Documentação de requisitos e histórias de usuário com rastreabilidade.

- Arquitetura de software modular, executada localmente e sem dependência de nuvem.

- Persistência das tentativas e amostras de telemetria em banco relacional.

- Suíte automatizada do backend com cobertura de linhas superior ao limite configurado.

- Construção do chassi e do labirinto modular, permitindo ensaios com o protótipo.

## 8.4 Pontos fracos e limitações

- Sensores infra-vermelho extremamente reativos.

- INA219 com construção muito suscetível a falhas.

- A descarga avançada da bateria provocou brownout durante a corrida 75.

- A taxa periódica de telemetria registrada no firmware integrado (4 Hz) ficou abaixo da taxa de 10 Hz definida no RNF38.

- A curva de 90° sem ré recebeu ajuste de firmware, mas a validação física final ainda estava pendente.

- A execução física dos labirintos 8 × 4 e 12 × 4 não foi realizada na documentação analisada.

- Os testes automatizados concentraram-se no backend; não foi criada suíte automatizada de frontend ou E2E.

- Há diferenças entre versões de documentos sobre o driver de motor e parâmetros dimensionais, exigindo controle de versão documental.

## 8.5 Recomendações para projetos futuros

- O maior investimento de um projeto como esse deve ser nos sensores.

- Desenvolver o próprio divisor de tensão e cálculo de resistor shunt para medir tensão, corrente e potência.

- Inspecionar continuidade, soldas e trilhas do INA219 e repetir a validação I²C na placa definitiva.

- Recarregar a bateria antes dos ensaios, registrar tensão sob carga e avaliar a alimentação durante acelerações e curvas.

- Reavaliar o regulador e a distribuição de potência para evitar quedas de tensão que reiniciem o ESP32.

- Executar ensaios controlados para elevar a telemetria de 4 Hz a 10 Hz, medindo latência e estabilidade do broker.

- Validar a curva sem ré e a conclusão do labirinto 4 × 4 após os ajustes de odometria.

- Expandir os ensaios físicos para 8 × 4 e 12 × 4 somente após estabilizar o comportamento no 4 × 4.

- Criar testes automatizados para o frontend e cenários E2E que reproduzam o ciclo completo de execução.

- Manter um registro único das versões de hardware, pinagem, dimensões e taxas de comunicação para evitar divergências entre documentos.

## 8.6 Questões em aberto

- Diagnóstico do barramento I²C e recuperação da leitura real do INA219 na placa final.

- Confirmação da autonomia e do comportamento do sistema com a bateria em condição de carga adequada.

- Validação física da curva de 90° sem ré e da conclusão do percurso 4 × 4.

- Execução física dos desafios 8 × 4 e 12 × 4.

- Verificação de conformidade da taxa de telemetria com o RNF38.

- Registro da aprovação final do orientador, que aparece pendente na matriz de integração.

# 9 CONCLUSÃO

O Projeto Integrador 1 resultou no desenvolvimento de uma solução multidisciplinar composta pelo robô Micromouse Rato Cego e por uma plataforma de supervisão e persistência de dados. A equipe projetou e fabricou o chassi, construiu um labirinto modular, integrou sensores, motores, encoders e alimentação ao ESP32 e desenvolveu uma arquitetura de software com MQTT, backend Spring Boot, frontend React e PostgreSQL.

Os resultados de software foram consistentes: a suíte do backend executou 88 testes sem falhas e atingiu 84,26% de cobertura de linhas. A interface permitiu acompanhar trajetos simulados, interromper tentativas e consultar dados armazenados. Na integração física, a corrida 45 registrou um percurso de 1,97 m com correspondência entre o deslocamento observado e a grade virtual, demonstrando progresso na integração da odometria e da telemetria.

Apesar dos avanços alcançados durante o desenvolvimento do projeto, constatou-se que a escolha inicial dos sensores representou uma falha na concepção do sistema. Embora o robô tenha demonstrado capacidade de resolver dois labirintos durante a competição, seu desempenho estava condicionado a determinadas condições do ambiente. Em situações específicas, principalmente na presença de interferências de radiação infravermelha, os sensores poderiam apresentar leituras inconsistentes, comprometendo o funcionamento do robô. Dessa forma, embora os resultados obtidos na competição tenham sido positivos, a solução adotada não garantia um funcionamento confiável em diferentes condições de operação.

# REFERÊNCIAS

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Termo de Abertura do Projeto — Rato Cego. 2026.

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Requisitos do projeto Rato Cego. 2026.

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Projeto Conceitual de Software. 2026.

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Projeto Conceitual de Hardware. 2026.

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Projeto Conceitual de Energia. 2026.

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Projeto Conceitual de Estruturas. 2026.

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Cronograma e Orçamento do Projeto. 2026.

- UNIVERSIDADE DE BRASÍLIA. Faculdade de Ciências e Tecnologias em Engenharia. Grupo 02. Testes de Hardware; Testes de Estrutura; Testes de Energia; Testes de Software; Testes de Integração. 2026.

- ESPRESSIF SYSTEMS. ESP32 Series Datasheet. Disponível em: https://documentation.espressif.com/esp32_datasheet_en.pdf.

- TEXAS INSTRUMENTS. INA219: Zero-Drift, Bidirectional Current/Power Monitor with I2C Interface. Disponível em: https://www.ti.com/lit/ds/symlink/ina219.pdf.

- TEXAS INSTRUMENTS. LM7805 3-Terminal 1A Positive Voltage Regulator. Referência indicada na documentação conceitual de hardware.

- STMicroelectronics. L298: Dual Full-Bridge Driver. Disponível em: https://www.st.com/resource/en/datasheet/l298.pdf.

- GENS ACE & TATTU. LiPo Battery: Safety Instructions and Warnings. Disponível em: https://genstattu.com/content/instock/Tattu-Soft-UAV-pack-Manual.pdf.

- OLIMPÍADA BRASILEIRA DE ROBÓTICA. Sobre a OBR. Disponível em: https://obr.robocup.org.br/sobre/.

- UNIVERSIDADE DE BRASÍLIA. UnB leva pódio na Competição Brasileira de Robótica 2023. UnB Notícias. Disponível em: https://noticias.unb.br/ensino/6927-unb-leva-podio-na-competicao-brasileira-de-robotica-2023.

# APÊNDICE A — IDENTIFICAÇÃO DAS SUBEQUIPES

A composição nominal das subequipes, conforme registrada no TAP, é apresentada novamente para facilitar a consulta durante a revisão do relatório.

| **Subequipe** | **Integrantes**                                                                                                                         |
|---------------|-----------------------------------------------------------------------------------------------------------------------------------------|
| Software      | Laryssa Felix Ribeiro Lopes; Leticia da Silva Monteiro; Maria Eduarda de Jezus Guimaraes; Pedro Augusto Moretti Moreira; Thiago Alencar |
| Hardware      | Gabriel Cavalcanti Monteiro; Maria Laura; Vinícius Araújo Oliveira; Gustavo Rodrigues de Noronha                                        |
| Energia       | Gabriel Andrade Magioli; Rafael Silva Wasconcelos; Pedro Gustavo Nunes Silva                                                            |
| Estruturas    | Heitor Santos Nobre; Henrique Brandao dos Santos; Pedro Augusto Ribeiro; Yasmim de Souza Santos; Pedro de Oliveira Calcado              |

# IDENTIFICAÇÃO DA VERSÃO DE ENTREGA

Repositório GitHub: https://github.com/fcte-pi1/2026_2_PI1_Grupo02_Bruno

Link permanente do commit utilizado para gerar este PDF: 
