# Painel de Monitoramento IoT com Telemetria em Tempo Real

Projeto integrando firmware em **ESP32** (sensor ultrassônico HC-SR04), servidor **Flask** e dashboard web com atualização em tempo real, além de um simulador em Python para testes sem hardware físico.

## Estrutura do Projeto

```text
iot-telemetry-dashboard/
├── backend/
│   ├── templates/
│   │   └── index.html
│   └── server.py
├── firmware/
│   └── esp32_sensor.ino
├── simulator/
│   └── mock_esp32.py
├── .gitignore
├── README.md
└── requirements.txt