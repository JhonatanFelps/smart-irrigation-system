# Smart Irrigation System

**Português:** [Versão em Português](#português) | **English:** [English Version](#english)

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Embedded Systems](https://img.shields.io/badge/Embedded_Systems-333333?style=for-the-badge)
![Automation](https://img.shields.io/badge/Automation-238636?style=for-the-badge)
![FSM](https://img.shields.io/badge/Architecture-Finite_State_Machine-7952B3?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Pending_Validation-orange?style=for-the-badge)

---

# Português

## Sobre o Projeto

O Sistema de Irrigação Inteligente é um projeto acadêmico desenvolvido no contexto do curso de Ciência da Computação da Universidade Tecnológica Federal do Paraná (UTFPR).

O objetivo do projeto é automatizar o processo de irrigação por meio do monitoramento da umidade do solo, utilizando Arduino, sensores analógicos, um servo motor e um display LCD.

O sistema identifica diferentes condições de umidade e controla um mecanismo de irrigação conforme as necessidades detectadas.

O projeto demonstra a aplicação prática de programação, eletrônica, automação e sistemas embarcados.

Este repositório apresenta duas versões:

- **Version 1.0 — Original Academic Version:** código original utilizando servo motor.
- **Version 2.0 — Refactored Edition:** versão aprimorada com uma arquitetura modular, máquina de estados e mecanismos de proteção por tempo limite.

## Objetivos

- Automatizar o processo de irrigação.
- Monitorar a umidade do solo.
- Classificar diferentes condições de umidade.
- Controlar dispositivos eletrônicos por meio de software.
- Exibir informações operacionais em tempo real.
- Contribuir para a utilização eficiente dos recursos hídricos.
- Aplicar conceitos de programação em C/C++.
- Desenvolver conhecimentos em sistemas embarcados.
- Aprimorar a qualidade e a manutenibilidade do software.

## Tecnologias Utilizadas

| Tecnologia | Aplicação |
|---|---|
| Arduino UNO R3 | Plataforma de controle |
| C/C++ | Programação do firmware |
| Servo.h | Controle do servo motor |
| LiquidCrystal.h | Comunicação com o display LCD |
| ADC | Conversão analógica para digital |
| Finite State Machine | Gerenciamento dos estados operacionais |
| millis() | Temporização não bloqueante |
| Visual Studio Code | Edição do código-fonte |
| Git e GitHub | Controle de versões |
| Markdown | Documentação técnica |
| Mermaid | Diagramas de arquitetura |

## Componentes Eletrônicos

| Componente | Quantidade | Finalidade |
|---|---:|---|
| Arduino UNO R3 | 1 | Processamento e controle |
| Sensor de umidade do solo | 1 | Monitoramento da umidade |
| Servo motor | 1 | Controle do mecanismo de irrigação |
| Display LCD 16x2 | 1 | Exibição de informações |
| Potenciômetro | 1 | Ajuste do contraste do LCD |
| Fonte de alimentação adequada | 1 | Alimentação dos componentes |
| Jumpers | Diversos | Conexões eletrônicas |

A lista representa os componentes principais associados à implementação com servo motor. Os requisitos elétricos e mecânicos devem ser verificados antes da montagem física.

## Arquitetura do Sistema

```mermaid
flowchart TD
    A[Sensor de umidade do solo] --> B[Arduino UNO R3]
    B --> C[Processamento das leituras]
    C --> D[Classificacao da umidade]
    D --> E[Maquina de estados]
    E --> F[Controle do servo motor]
    F --> G[Mecanismo de irrigacao]
    B --> H[Display LCD 16x2]
    B --> I[Monitor serial]
```

O diagrama representa a arquitetura funcional da versão refatorada.

## Funcionamento do Sistema

O sensor fornece uma leitura analógica ao Arduino, que realiza o processamento e a classificação das condições do solo.

Quando a leitura indica solo seco, o sistema apresenta um aviso no display LCD.

Caso a condição permaneça abaixo do limite configurado, o servo motor é acionado para abrir o mecanismo de irrigação.

Quando a umidade atinge o limite de recuperação ou o tempo máximo de irrigação é alcançado, o servo retorna à posição fechada.

Na versão refatorada, o sistema também possui um intervalo de absorção e um estado de falha por tempo limite.

## Pinagem

| Componente | Conexão | Pino Arduino |
|---|---|---|
| Sensor de umidade | Saída analógica | A0 |
| Servo motor | Sinal | D6 |
| LCD | RS | D12 |
| LCD | Enable | D11 |
| LCD | D4 | D5 |
| LCD | D5 | D4 |
| LCD | D6 | D3 |
| LCD | D7 | D2 |

A tabela apresenta os pinos de sinal utilizados pelo código-fonte. Não representa um esquema elétrico completo.

## Version 1.0 — Original Academic Version

Versão original do sistema, preservada para fins de documentação e comparação técnica.

### Características

- Leitura analógica do sensor de umidade.
- Controle de servo motor.
- Classificação do solo em seco, úmido e encharcado.
- Exibição de mensagens no display LCD.
- Avisos visuais durante a irrigação.
- Comunicação serial.
- Temporização utilizando delay().
- Controle de irrigação utilizando estrutura while.

### Classificação Original

| Leitura analógica | Condição do solo |
|---|---|
| 0 a 500 | Solo seco |
| 501 a 950 | Solo úmido |
| 951 a 1023 | Solo encharcado |

Esses limites correspondem à interpretação adotada pelo código original e dependem das características do sensor utilizado.

### Limitações Identificadas

- Temporização bloqueante.
- Múltiplas leituras analógicas em uma mesma decisão.
- Ausência de filtragem das amostras.
- Ausência de limite máximo de irrigação.
- Possibilidade de irrigação prolongada caso a leitura não se recupere.
- Ausência de histerese.
- Ausência de calibração configurável.
- Conversão aproximada da leitura para porcentagem.
- Código concentrado principalmente na função loop().
- Atualizações repetitivas do display LCD.

## Version 2.0 — Refactored Edition

A versão refatorada foi elaborada com foco em organização, legibilidade, modularização e melhoria da arquitetura do software.

A implementação preserva o controle por servo motor, a pinagem original e as três classificações de umidade.

### Melhorias Implementadas no Código

- Programação modular.
- Nomenclatura de variáveis e funções em inglês.
- Constantes configuráveis.
- Temporização não bloqueante utilizando millis().
- Máquina de estados finitos.
- Média de cinco amostras do sensor.
- Normalização da leitura entre 0 e 100.
- Parâmetros configuráveis de calibração.
- Histerese entre abertura e fechamento.
- Tempo máximo de irrigação.
- Intervalo de absorção.
- Estado de falha por timeout.
- Inicialização do servo na posição fechada.
- Informações detalhadas no monitor serial.
- Atualizações periódicas do display LCD.

## Máquina de Estados

A versão 2.0 utiliza uma máquina de estados finitos (Finite State Machine — FSM).

```mermaid
stateDiagram-v2
    [*] --> MONITORING

    MONITORING --> WARNING: Solo seco

    WARNING --> MONITORING: Umidade recuperada

    WARNING --> IRRIGATING: Tempo de aviso concluido

    IRRIGATING --> COOLDOWN: Limite de recuperacao atingido

    IRRIGATING --> FAULT: Tempo maximo excedido

    COOLDOWN --> MONITORING: Intervalo concluido

    FAULT --> MONITORING: Reinicializacao manual
```

| Estado | Responsabilidade |
|---|---|
| MONITORING | Monitorar as condições do solo |
| WARNING | Aguardar e confirmar a necessidade de irrigação |
| IRRIGATING | Manter o mecanismo de irrigação aberto |
| COOLDOWN | Aguardar a absorção da água |
| FAULT | Interromper a irrigação e exigir reinicialização manual |

## Comparativo entre Versões

| Característica | V1.0 Original | V2.0 Refatorada |
|---|---|---|
| Servo motor | Sim | Sim |
| Display LCD 16x2 | Sim | Sim |
| Classificação do solo | Três condições | Três condições |
| Temporização | delay() | millis() |
| Arquitetura | Procedural | Máquina de estados |
| Leitura do sensor | Leituras individuais | Média de cinco amostras |
| Calibração configurável | Não | Sim |
| Normalização de 0 a 100 | Não | Sim |
| Histerese | Não | Sim |
| Limite máximo de irrigação | Não | Sim |
| Intervalo de absorção | Não | Sim |
| Estado de falha por timeout | Não | Sim |
| Diagnóstico serial | Básico | Detalhado |
| Modularização | Básica | Funções independentes |
| Manutenibilidade | Básica | Aprimorada |

## Configurações da Versão 2.0

| Parâmetro | Valor inicial |
|---|---|
| Entrada do sensor | A0 |
| Pino do servo | D6 |
| Calibração de solo seco | 0 |
| Calibração de solo úmido | 1023 |
| Limite de solo seco | 500 |
| Limite de recuperação | 550 |
| Limite de solo encharcado | 950 |
| Posição fechada do servo | 0 graus |
| Posição aberta do servo | 90 graus |
| Amostras por medição | 5 |
| Intervalo entre amostras | 1 segundo |
| Tempo de aviso | 10 segundos |
| Tempo máximo de irrigação | 20 segundos |
| Intervalo de absorção | 60 segundos |
| Comunicação serial | 9600 baud |

Os valores apresentados são parâmetros iniciais configuráveis e ainda precisam de validação experimental.

A porcentagem exibida representa uma estimativa relativa baseada na calibração do sensor, não uma medição científica do teor de água no solo.

## Estrutura do Repositório

```text
smart-irrigation-system/
├── assets/
│   ├── diagrams/
│   └── images/
├── docs/
│   └── academic-paper.pdf
├── original/
│   └── smart_irrigation_original/
│       └── smart_irrigation_original.ino
├── src/
│   └── smart_irrigation/
│       └── smart_irrigation.ino
└── README.md
```

## Como Executar

### Pré-requisitos

- Arduino IDE.
- Arduino UNO ou simulador compatível.
- Biblioteca Servo.
- Biblioteca LiquidCrystal.
- Componentes eletrônicos compatíveis.

### Execução

1. Baixe ou clone o repositório.
2. Abra o arquivo smart_irrigation.ino no Arduino IDE.
3. Verifique a disponibilidade das bibliotecas necessárias.
4. Selecione a placa Arduino UNO.
5. Revise a pinagem e a calibração do sensor.
6. Compile o código-fonte.
7. Realize os testes inicialmente em ambiente controlado.
8. Abra o monitor serial utilizando 9600 baud.

Antes de conectar o mecanismo de irrigação, verifique a alimentação do servo, sua posição inicial e os limites mecânicos.

## Código-Fonte

- [Código original — Version 1.0](original/smart_irrigation_original/smart_irrigation_original.ino)
- [Código refatorado — Version 2.0](src/smart_irrigation/smart_irrigation.ino)

## Documentação Acadêmica

O projeto está relacionado ao trabalho acadêmico Sistema de Irrigação Inteligente, desenvolvido no contexto da Universidade Tecnológica Federal do Paraná.

[Consultar artigo acadêmico (PDF)](docs/academic-paper.pdf)

### Nota sobre a documentação

O artigo acadêmico descreve uma implementação de irrigação baseada em módulo relé e bomba de água.

Os códigos disponibilizados neste repositório utilizam uma abordagem com servo motor.

Essas diferenças foram preservadas e documentadas para distinguir o material acadêmico das implementações de software apresentadas no portfólio.

## Validação e Testes

A versão 2.0 foi submetida a uma revisão estática inicial do código.

As seguintes atividades permanecem pendentes:

- [ ] Compilação no Arduino IDE.
- [ ] Simulação do circuito.
- [ ] Validação das leituras do sensor.
- [ ] Validação das posições do servo.
- [ ] Verificação do display LCD.
- [ ] Teste das transições entre estados.
- [ ] Teste do limite máximo de irrigação.
- [ ] Teste da histerese.
- [ ] Teste do intervalo de absorção.
- [ ] Validação em hardware real.

Nenhum resultado de teste da versão refatorada é apresentado como comprovado antes da realização dessas verificações.

## Conhecimentos Aplicados

- Programação em C/C++.
- Sistemas embarcados.
- Microcontroladores.
- Automação.
- Eletrônica básica.
- Leitura de sensores analógicos.
- Controle de atuadores.
- Máquinas de estados finitos.
- Programação não bloqueante.
- Refatoração de código.
- Modularização de software.
- Análise de requisitos.
- Tratamento de condições de falha.
- Documentação técnica.
- Controle de versões.

## Melhorias Futuras

- Simulação utilizando Wokwi.
- Validação do firmware em hardware.
- Calibração experimental do sensor.
- Detecção de falhas do sensor.
- Monitoramento do nível do reservatório.
- Monitoramento da posição real do mecanismo de irrigação.
- Aprimoramento dos mecanismos de segurança.
- Integração com ESP32.
- Monitoramento remoto via Wi-Fi.
- Integração com plataformas IoT.
- Desenvolvimento de dashboard.
- Implementação de testes automatizados.

## Status do Projeto

Protótipo acadêmico com uma versão refatorada destinada à apresentação em portfólio profissional.

A versão 2.0 ainda necessita de compilação, simulação e validação experimental.

O estado FAULT interrompe o comando de irrigação após um timeout, mas não garante a detecção de todas as falhas elétricas, mecânicas ou de abastecimento.

O projeto não está homologado para utilização comercial ou operação autônoma sem supervisão.

---

[Voltar ao início](#smart-irrigation-system) | [English Version](#english)

---

# English

## About the Project

The Smart Irrigation System is an academic project developed in the context of the Computer Science program at the Federal University of Technology – Paraná (UTFPR).

The project aims to automate irrigation through soil moisture monitoring using Arduino, analog sensors, a servo motor and an LCD display.

The system identifies different soil moisture conditions and controls an irrigation mechanism according to the detected requirements.

The project demonstrates practical applications of programming, electronics, automation and embedded systems.

This repository presents two versions:

- **Version 1.0 — Original Academic Version:** original servo-based source code.
- **Version 2.0 — Refactored Edition:** improved version featuring modular architecture, a finite state machine and timeout protection.

## Project Objectives

- Automate the irrigation process.
- Monitor soil moisture.
- Classify different moisture conditions.
- Control electronic devices through software.
- Display operational information in real time.
- Contribute to efficient water usage.
- Apply C/C++ programming concepts.
- Develop embedded systems skills.
- Improve software quality and maintainability.

## Technologies Used

| Technology | Application |
|---|---|
| Arduino UNO R3 | Control platform |
| C/C++ | Firmware development |
| Servo.h | Servo motor control |
| LiquidCrystal.h | LCD communication |
| ADC | Analog-to-digital conversion |
| Finite State Machine | Operational state management |
| millis() | Non-blocking timing |
| Visual Studio Code | Source code editing |
| Git and GitHub | Version control |
| Markdown | Technical documentation |
| Mermaid | Architecture diagrams |

## Electronic Components

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino UNO R3 | 1 | Processing and control |
| Soil moisture sensor | 1 | Moisture monitoring |
| Servo motor | 1 | Irrigation mechanism control |
| 16x2 LCD | 1 | Information display |
| Potentiometer | 1 | LCD contrast adjustment |
| Suitable power supply | 1 | Component power |
| Jumper wires | Multiple | Electronic connections |

This list represents the main components associated with the servo-based implementation. Electrical and mechanical requirements must be verified before physical assembly.

## System Architecture

[View system architecture diagram](#arquitetura-do-sistema)

## System Operation

The soil moisture sensor provides analog readings to the Arduino, which processes and classifies the soil conditions.

When the measured value indicates dry soil, the system displays a warning on the LCD.

If the soil remains below the configured threshold, the servo motor opens the irrigation mechanism.

When the moisture recovery threshold or maximum irrigation duration is reached, the servo returns to its closed position.

The refactored version also introduces a water absorption cooldown and a timeout fault state.

## Pin Assignments

| Component | Connection | Arduino Pin |
|---|---|---|
| Moisture sensor | Analog output | A0 |
| Servo motor | Signal | D6 |
| LCD | RS | D12 |
| LCD | Enable | D11 |
| LCD | D4 | D5 |
| LCD | D5 | D4 |
| LCD | D6 | D3 |
| LCD | D7 | D2 |

This table documents the signal pins used by the source code. It is not a complete electrical wiring diagram.

## Version 1.0 — Original Academic Version

The original system source code is preserved for documentation and technical comparison.

### Features

- Analog soil moisture readings.
- Servo motor control.
- Dry, moist and saturated soil classification.
- LCD status messages.
- Visual irrigation warnings.
- Serial communication.
- Timing based on delay().
- Irrigation control using a while loop.

### Original Soil Classification

| Analog reading | Soil condition |
|---|---|
| 0–500 | Dry soil |
| 501–950 | Moist soil |
| 951–1023 | Saturated soil |

These thresholds follow the original source code interpretation and depend on the sensor characteristics.

### Identified Limitations

- Blocking execution.
- Multiple sensor readings within a single decision.
- No sample filtering.
- No maximum irrigation duration.
- Potentially prolonged irrigation if the sensor reading does not recover.
- No moisture hysteresis.
- No configurable calibration.
- Approximate percentage conversion.
- Logic concentrated mainly in the loop() function.
- Repetitive LCD updates.

## Version 2.0 — Refactored Edition

The refactored version focuses on software organization, readability, modularization and architectural improvements.

It preserves the original servo control, pin assignments and three soil moisture classifications.

### Implemented Code Improvements

- Modular programming.
- English variable and function naming.
- Configurable constants.
- Non-blocking timing using millis().
- Finite State Machine architecture.
- Five-sample sensor averaging.
- Normalized readings from 0 to 100.
- Configurable calibration parameters.
- Opening and closing hysteresis.
- Maximum irrigation duration.
- Water absorption cooldown.
- Timeout fault state.
- Closed servo initialization.
- Detailed serial diagnostics.
- Periodic LCD updates.

## Finite State Machine

The refactored version implements five operational states.

| State | Responsibility |
|---|---|
| MONITORING | Monitor soil conditions |
| WARNING | Confirm irrigation requirements |
| IRRIGATING | Keep the irrigation mechanism open |
| COOLDOWN | Allow water absorption |
| FAULT | Stop irrigation and require manual reset |

[View state machine diagram](#máquina-de-estados)

## Version Comparison

| Feature | V1.0 Original | V2.0 Refactored |
|---|---|---|
| Servo motor | Yes | Yes |
| 16x2 LCD | Yes | Yes |
| Soil classification | Three conditions | Three conditions |
| Timing | delay() | millis() |
| Architecture | Procedural | Finite State Machine |
| Sensor readings | Individual readings | Five-sample average |
| Configurable calibration | No | Yes |
| Normalization from 0 to 100 | No | Yes |
| Moisture hysteresis | No | Yes |
| Maximum irrigation duration | No | Yes |
| Absorption cooldown | No | Yes |
| Timeout fault state | No | Yes |
| Serial diagnostics | Basic | Detailed |
| Modularization | Basic | Independent functions |
| Maintainability | Basic | Improved |

## Version 2.0 Configuration

| Parameter | Initial value |
|---|---|
| Sensor input | A0 |
| Servo pin | D6 |
| Dry calibration | 0 |
| Wet calibration | 1023 |
| Dry threshold | 500 |
| Recovery threshold | 550 |
| Saturation threshold | 950 |
| Closed servo position | 0 degrees |
| Open servo position | 90 degrees |
| Samples per measurement | 5 |
| Sampling interval | 1 second |
| Warning duration | 10 seconds |
| Maximum irrigation duration | 20 seconds |
| Cooldown duration | 60 seconds |
| Serial baud rate | 9600 |

These values are initial configurable parameters and require experimental validation.

The displayed moisture percentage is a relative estimate based on sensor calibration, rather than a scientific measurement of soil water content.

## Repository Structure

```text
smart-irrigation-system/
├── assets/
│   ├── diagrams/
│   └── images/
├── docs/
│   └── academic-paper.pdf
├── original/
│   └── smart_irrigation_original/
│       └── smart_irrigation_original.ino
├── src/
│   └── smart_irrigation/
│       └── smart_irrigation.ino
└── README.md
```

## Getting Started

### Requirements

- Arduino IDE.
- Arduino UNO or compatible simulator.
- Servo library.
- LiquidCrystal library.
- Compatible electronic components.

### Execution

1. Download or clone this repository.
2. Open smart_irrigation.ino in Arduino IDE.
3. Verify that the required libraries are available.
4. Select the Arduino UNO board.
5. Review pin assignments and sensor calibration.
6. Compile the source code.
7. Perform initial tests in a controlled environment.
8. Open the serial monitor at 9600 baud.

Before connecting the irrigation mechanism, verify the servo power supply, initial position and mechanical limits.

## Source Code

- [Original source code — Version 1.0](original/smart_irrigation_original/smart_irrigation_original.ino)
- [Refactored source code — Version 2.0](src/smart_irrigation/smart_irrigation.ino)

## Academic Documentation

This project is associated with the academic paper Sistema de Irrigação Inteligente, developed in the context of the Federal University of Technology – Paraná.

[Read the academic paper in Portuguese (PDF)](docs/academic-paper.pdf)

### Documentation Note

The academic paper describes a relay-based irrigation implementation using a water pump.

The source code available in this repository follows a servo-based approach.

These differences are documented to distinguish the original academic material from the software implementations presented in this portfolio.

## Testing and Validation

Version 2.0 has undergone an initial static code review.

The following activities remain pending:

- [ ] Arduino IDE compilation.
- [ ] Circuit simulation.
- [ ] Sensor reading validation.
- [ ] Servo position validation.
- [ ] LCD functionality verification.
- [ ] State transition testing.
- [ ] Irrigation timeout testing.
- [ ] Hysteresis testing.
- [ ] Cooldown testing.
- [ ] Physical hardware validation.

No refactored-version test results are presented as verified before these activities have been performed.

## Applied Skills

- C/C++ Programming.
- Embedded Systems.
- Microcontrollers.
- Automation.
- Basic Electronics.
- Analog Sensor Reading.
- Actuator Control.
- Finite State Machines.
- Non-blocking Programming.
- Code Refactoring.
- Software Modularization.
- Requirements Analysis.
- Fault Condition Handling.
- Technical Documentation.
- Version Control.

## Future Improvements

- Wokwi circuit simulation.
- Hardware firmware validation.
- Experimental sensor calibration.
- Sensor fault detection.
- Water reservoir level monitoring.
- Irrigation mechanism position monitoring.
- Improved safety mechanisms.
- ESP32 integration.
- Remote Wi-Fi monitoring.
- IoT platform integration.
- Monitoring dashboard development.
- Automated testing.

## Project Status

Academic prototype with a refactored version intended for professional portfolio presentation.

Version 2.0 still requires compilation, simulation and experimental validation.

The FAULT state stops the irrigation command after a timeout but does not guarantee detection of every electrical, mechanical or water supply failure.

The project is not certified for commercial deployment or unattended operation.

---

[Back to Top](#smart-irrigation-system) | [Versão em Português](#português)

---

## Galeria / Project Gallery

### Sistema de Irrigação / Irrigation System

<p align="center">
  <img src="assets/images/irrigation-system.png" alt="Smart Irrigation System" width="85%">
</p>

### Componentes / Electronic Components

<p align="center">
  <img src="assets/images/components.png" alt="Electronic Components" width="85%">
</p>

### Esquema Eletrônico / Circuit Diagram

<p align="center">
  <img src="assets/images/circuit-diagram.png" alt="Circuit Diagram" width="85%">
</p>

### Funcionamento do Sistema / System Operation

<p align="center">
  <img src="assets/images/system-working.png" alt="System Operation" width="85%">
</p>

### Código Original / Original Source Code

<p align="center">
  <img src="assets/images/original-source-code.png" alt="Original Source Code" width="85%">
</p>

> As imagens representam materiais de referência do projeto original e não comprovam a validação da versão refatorada 2.0.
>
> These images represent reference materials from the original project and do not constitute validation of the refactored Version 2.0.

---


## Autor / Author

**Jhonatan Felipe de Oliveira Rosa**

IT Professional | Computer Science Student

Technical Support · Software Development · Embedded Systems · Automation

Profissional de Tecnologia da Informação, técnico em Análise e Desenvolvimento de Sistemas e graduando em Ciência da Computação.

IT professional with a technical diploma in Systems Analysis and Development, currently pursuing a Bachelor's degree in Computer Science.

[![LinkedIn](https://img.shields.io/badge/LinkedIn-0077B5?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/jhonatanfelipedeoliveirarosa)

[![GitHub](https://img.shields.io/badge/GitHub-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/JhonatanFelps)

---

## Referências / References

- Arduino Official Documentation: https://docs.arduino.cc/
- Arduino Language Reference: https://docs.arduino.cc/language-reference/
- Arduino Servo Library: https://github.com/arduino-libraries/Servo
- Arduino LiquidCrystal Library: https://github.com/arduino-libraries/LiquidCrystal
- Wokwi Documentation: https://docs.wokwi.com/
- [Academic Paper](docs/academic-paper.pdf)

---

<p align="center">
  <strong>Developed by Jhonatan Felipe de Oliveira Rosa</strong>
  <br>
  Technology, problem-solving and continuous learning.
</p>

<p align="center">
  <a href="#smart-irrigation-system">↑ Back to Top / Voltar ao início</a>
</p>
