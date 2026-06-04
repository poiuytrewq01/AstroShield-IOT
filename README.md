ASTROSHIELD IOT
Estacao cidada de monitoramento de detritos espaciais — FIAP Global Solution 2025
Disciplina: Disruptive Architectures: IoT, IOB & Generative IA
INTEGRANTES
NomeRMArtur565597Matheus Arazin Oliveira556649Pedro Gabriel Claes566058Kevin Martins563454
DESCRICAO
O AstroShield IoT e uma estacao de monitoramento ambiental que simula a deteccao de detritos espaciais em reentrada atmosferica. O sistema utiliza um ESP32 para coletar dados de temperatura e umidade, detectar clarao via botao, e comunicar alertas em tempo real via MQTT para um dashboard Node-RED.
HARDWARE
ComponentePino ESP32DHT22 (temperatura/umidade)GPIO 13Botao (deteccao de clarao)GPIO 25LED Verde (status normal)GPIO 26LED Vermelho (alerta)GPIO 27OLED SSD1306 128x64 SDAGPIO 21OLED SSD1306 128x64 SCLGPIO 22
TOPICOS MQTT
Broker: broker.hivemq.com — Porta 1883
TopicoDirecaoDescricaoPayloadastroshield/temperaturaESP32 para Node-REDLeitura do DHT22 a cada 3s{"temperatura":24.0,"umidade":40.0,"timestamp":12345}astroshield/alertaESP32 para Node-REDClarao detectado ou temp maior que 40C{"tipo":"clarao","temperatura":24.0,"timestamp":12345}astroshield/statusNode-RED para ESP32Status do dashboard{"status":"online","mensagem":"Dashboard ativo"}astroshield/comandoNode-RED para ESP32Comandos de controle{"comando":"reset"}
FUNCIONAMENTO
Status normal: LED verde aceso, OLED exibe temperatura e umidade em tempo real.
Alerta por clarao: pressionar o botao simula deteccao de clarao. LED verde apaga, LED vermelho pisca, OLED exibe CLARAO DETECTADO.
Alerta por temperatura: se temperatura maior que 40C, alerta automatico e disparado.
Reset: segundo clique no botao ou comando reset via Node-RED restaura o estado normal.
DASHBOARD NODE-RED
Acesse em: http://localhost:1880/ui
Sensores: gauges de temperatura e umidade com grafico historico.
Alertas: exibe ultimo alerta recebido via MQTT.
Controle: botoes Reset Alerta e Teste LED.
COMO EXECUTAR
SIMULACAO WOKWI
Acesse o projeto: https://wokwi.com/projects/465628218459149313
Clique em Play.
Aguarde MQTT Conectado ao broker no Serial Monitor.
NODE-RED
npm install -g --unsafe-perm node-red
node-red
Acesse http://localhost:1880
Menu Import, selecione flows.json
Clique Deploy
Dashboard em http://localhost:1880/ui
ARQUIVOS
sketch.ino — Codigo do ESP32 com Wi-Fi, MQTT, OLED e LEDs
diagram.json — Circuito Wokwi
libraries.txt — Bibliotecas necessarias
flows.json — Flow Node-RED com dashboard
README.md — Documentacao
LINKS
Repositorio GitHub: https://github.com/poiuytrewq01/AstroShield-IOT
Wokwi: https://wokwi.com/projects/465628218459149313
Video: (inserir link YouTube apos gravacao)
