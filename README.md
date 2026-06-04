# 🛰️ AstroShield IoT

Estação cidadã de monitoramento de detritos espaciais — FIAP Global Solution 2025  
**Disciplina:** Disruptive Architectures: IoT, IOB & Generative IA

---

## 👥 Integrantes

| Nome | RM |
|---|---|
| Artur | 565597 |
| Matheus Arazin Oliveira | 556649 |
| Pedro Gabriel Claes | 566058 |
| Kevin Martins | 563454 |

---

## 📋 Descrição

O AstroShield IoT é uma estação de monitoramento ambiental que simula a detecção de detritos espaciais em reentrada atmosférica. O sistema utiliza um ESP32 para coletar dados de temperatura e umidade, detectar clarões via botão, e comunicar alertas em tempo real via MQTT para um dashboard Node-RED.

---

## 🔧 Hardware

| Componente | Pino ESP32 |
|---|---|
| DHT22 (temperatura/umidade) | GPIO 13 |
| Botão (detecção de clarão) | GPIO 25 |
| LED Verde (status normal) | GPIO 26 |
| LED Vermelho (alerta) | GPIO 27 |
| OLED SSD1306 128x64 — SDA | GPIO 21 |
| OLED SSD1306 128x64 — SCL | GPIO 22 |

---

## 📡 Tópicos MQTT

**Broker:** `broker.hivemq.com` — Porta `1883`

| Tópico | Direção | Descrição | Payload |
|---|---|---|---|
| `astroshield/temperatura` | ESP32 → Node-RED | Leitura do DHT22 a cada 3s | `{"temperatura":24.0,"umidade":40.0,"timestamp":12345}` |
| `astroshield/alerta` | ESP32 → Node-RED | Clarão detectado ou temp >40°C | `{"tipo":"clarao","temperatura":24.0,"timestamp":12345}` |
| `astroshield/status` | Node-RED → ESP32 | Status do dashboard | `{"status":"online","mensagem":"Dashboard ativo"}` |
| `astroshield/comando` | Node-RED → ESP32 | Comandos de controle | `{"comando":"reset"}` ou `{"comando":"teste"}` |

---

## ⚙️ Funcionamento

- **Status normal:** LED verde aceso, OLED exibe temperatura e umidade em tempo real
- **Alerta por clarão:** pressionar o botão simula detecção de clarão — LED verde apaga, LED vermelho pisca, OLED exibe `!! CLARAO !!`
- **Alerta por temperatura:** se temperatura >40°C, alerta automático é disparado
- **Reset:** segundo clique no botão ou comando `reset` via Node-RED restaura o estado normal

---

## 🖥️ Dashboard Node-RED

Acesse em: `http://localhost:1880/ui`

- **Sensores:** gauges de temperatura (°C) e umidade (%) com gráfico histórico
- **Alertas:** exibe último alerta recebido via MQTT
- **Controle:** botões Reset Alerta e Teste LED

---

## 🚀 Como executar

### Simulação (Wokwi)

1. Acesse o projeto: [https://wokwi.com/projects/465628218459149313](https://wokwi.com/projects/465628218459149313)
2. Clique em **Play**
3. Aguarde `[MQTT] Conectado ao broker.` no Serial Monitor

### Node-RED

```bash
npm install -g --unsafe-perm node-red
cd %USERPROFILE%\.node-red
npm install node-red-dashboard
node-red
```

1. Acesse `http://localhost:1880`
2. Menu (≡) → **Import** → selecione `flows.json`
3. Clique **Deploy**
4. Dashboard em `http://localhost:1880/ui`

---

## 📁 Arquivos

```
/
├── sketch.ino       — Código do ESP32 (Wi-Fi + MQTT + OLED + LEDs)
├── diagram.json     — Circuito Wokwi
├── libraries.txt    — Bibliotecas necessárias
├── flows.json       — Flow Node-RED com dashboard
└── README.md        — Este arquivo
```

---

## 🔗 Links

- **Repositório GitHub:** [github.com/poiuytrewq01/AstroShield-IoT](https://github.com/poiuytrewq01/AstroShield-IoT)
- **Vídeo demonstração:** (inserir link YouTube)
- **Wokwi:** [https://wokwi.com/projects/465628218459149313](https://wokwi.com/projects/465628218459149313)
