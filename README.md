# ASTROSHIELD IOT

Estacao cidada de monitoramento de detritos espaciais — FIAP Global Solution 2025

Disciplina: Disruptive Architectures: IoT, IOB & Generative IA

---

## INTEGRANTES

| Nome | RM |
|---|---|
| Artur | 565597 |
| Matheus Arazin Oliveira | 556649 |
| Pedro Gabriel Claes | 566058 |
| Kevin Martins | 563454 |

---

## DESCRICAO

O AstroShield IoT e uma estacao de monitoramento ambiental que simula a deteccao de detritos espaciais em reentrada atmosferica. O sistema utiliza um ESP32 para coletar dados de temperatura e umidade, detectar clarao via botao, e comunicar alertas em tempo real via MQTT para um dashboard Node-RED.

---

## HARDWARE

| Componente | Pino ESP32 |
|---|---|
| DHT22 (temperatura/umidade) | GPIO 13 |
| Botao (deteccao de clarao) | GPIO 25 |
| LED Verde (status normal) | GPIO 26 |
| LED Vermelho (alerta) | GPIO 27 |
| OLED SSD1306 128x64 SDA | GPIO 21 |
| OLED SSD1306 128x64 SCL | GPIO 22 |

---

## TOPICOS MQTT

Broker: `broker.hivemq.com` — Porta `1883`

| Topico | Direcao | Descricao | Payload |
|---|---|---|---|
| astroshield/temperatura | ESP32 para Node-RED | Leitura do DHT22 a cada 3s | {"temperatura":24.0,"umidade":40.0,"timestamp":12345} |
| astroshield/alerta | ESP32 para Node-RED | Clarao detectado ou temp maior que 40C | {"tipo":"clarao","temperatura":24.0,"timestamp":12345} |
| astroshield/status | Node-RED para ESP32 | Status do dashboard | {"status":"online","mensagem":"Dashboard ativo"} |
| astroshield/comando | Node-RED para ESP32 | Comandos de controle | {"comando":"reset"} |

---

## FUNCIONAMENTO

**Status normal:** LED verde aceso, OLED exibe temperatura e umidade em tempo real.

**Alerta por clarao:** pressionar o botao simula deteccao de clarao. LED verde apaga, LED vermelho pisca, OLED exibe CLARAO DETECTADO.

**Alerta por temperatura:** se temperatura maior que 40C, alerta automatico e disparado.

**Reset:** segundo clique no botao ou comando reset via Node-RED restaura o estado normal.

---

## DASHBOARD NODE-RED

Acesse em: http://localhost:1880/ui

- Sensores: gauges de temperatura e umidade com grafico historico
- Alertas: exibe ultimo alerta recebido via MQTT
- Controle: botoes Reset Alerta e Teste LED

---

## COMO EXECUTAR

**Simulacao Wokwi**

1. Acesse: https://wokwi.com/projects/465628218459149313
2. Clique em Play
3. Aguarde `[MQTT] Conectado ao broker.` no Serial Monitor

**Node-RED**

```
npm install -g --unsafe-perm node-red
node-red
```

1. Acesse http://localhost:1880
2. Menu Import, selecione flows.json
3. Clique Deploy
4. Dashboard em http://localhost:1880/ui

---

## ARQUIVOS

| Arquivo | Descricao |
|---|---|
| sketch.ino | Codigo do ESP32 com Wi-Fi, MQTT, OLED e LEDs |
| diagram.json | Circuito Wokwi |
| libraries.txt | Bibliotecas necessarias |
| flows.json | Flow Node-RED com dashboard |
| README.md | Documentacao |

---

## LINKS

- Repositorio: https://github.com/poiuytrewq01/AstroShield-IOT
- Wokwi: https://wokwi.com/projects/465628218459149313
- Video: https://youtu.be/broCG6L6sMk?si=G5kZgeYT4Qh-UJYo
