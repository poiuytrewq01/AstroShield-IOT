#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <U8g2lib.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define DHTPIN         13
#define DHTTYPE        DHT22
#define PIN_BOTAO      25
#define PIN_LED_VERDE  26
#define PIN_LED_VERM   27

const char* WIFI_SSID   = "Wokwi-GUEST";
const char* WIFI_PASS   = "";
const char* MQTT_BROKER = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;
const char* CLIENT_ID   = "astroshield-esp32";

const char* TOPIC_TEMP    = "astroshield/temperatura";
const char* TOPIC_ALERTA  = "astroshield/alerta";
const char* TOPIC_STATUS  = "astroshield/status";
const char* TOPIC_COMANDO = "astroshield/comando";

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE, 22, 21);
DHT dht(DHTPIN, DHTTYPE);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

bool  emAlerta  = false;
bool  botaoAnt  = HIGH;
bool  ledPisca  = false;
float tempAtual = 0.0;
float umidAtual = 0.0;

unsigned long tLeitura = 0;
unsigned long tDisplay = 0;
unsigned long tPisca   = 0;
unsigned long tRecon   = 0;

void desenharTelaStatus() {
  char buf[24];
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x10_tf);
  oled.drawStr(14, 10, "* AstroShield *");
  oled.drawHLine(0, 14, 128);
  oled.setFont(u8g2_font_7x13_tf);
  snprintf(buf, sizeof(buf), "Temp:  %.1f C", tempAtual);
  oled.drawStr(0, 32, buf);
  snprintf(buf, sizeof(buf), "Umid:  %.0f %%", umidAtual);
  oled.drawStr(0, 50, buf);
  oled.setFont(u8g2_font_5x7_tf);
  oled.drawStr(0, 63, mqtt.connected() ? "MQTT: OK  |  Online" : "MQTT: Conectando...");
  oled.sendBuffer();
}

void desenharTelaAlerta() {
  oled.clearBuffer();
  oled.drawFrame(0, 0, 128, 64);
  oled.setFont(u8g2_font_10x20_tf);
  oled.drawStr(55, 24, "!");
  oled.setFont(u8g2_font_7x13B_tf);
  oled.drawStr(14, 44, "!! CLARAO !!");
  oled.setFont(u8g2_font_5x7_tf);
  oled.drawStr(8, 58, "Detrito detectado");
  oled.sendBuffer();
}

void desenharTelaConectando(const char* msg) {
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x10_tf);
  oled.drawStr(14, 10, "* AstroShield *");
  oled.drawHLine(0, 14, 128);
  oled.setFont(u8g2_font_5x7_tf);
  oled.drawStr(0, 32, msg);
  oled.sendBuffer();
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

  if (String(topic) == TOPIC_COMANDO) {
    if (msg.indexOf("reset") >= 0) {
      emAlerta  = false;
      ledPisca  = false;
      digitalWrite(PIN_LED_VERDE, HIGH);
      digitalWrite(PIN_LED_VERM,  LOW);
      Serial.println("[CMD] Alerta resetado via MQTT.");
    }
  }
}

void conectarWifi() {
  desenharTelaConectando("Conectando WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
    delay(500);
    tentativas++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("[WiFi] Conectado: " + WiFi.localIP().toString());
  } else {
    Serial.println("[WiFi] Falha ao conectar.");
  }
}

void conectarMQTT() {
  if (WiFi.status() != WL_CONNECTED) return;
  desenharTelaConectando("Conectando MQTT...");
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  int tentativas = 0;
  while (!mqtt.connected() && tentativas < 5) {
    mqtt.connect(CLIENT_ID);
    delay(1000);
    tentativas++;
  }
  if (mqtt.connected()) {
    mqtt.subscribe(TOPIC_STATUS);
    mqtt.subscribe(TOPIC_COMANDO);
    Serial.println("[MQTT] Conectado ao broker.");
  } else {
    Serial.println("[MQTT] Falha ao conectar ao broker.");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOTAO,     INPUT_PULLUP);
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_VERM,  OUTPUT);
  digitalWrite(PIN_LED_VERDE, HIGH);
  digitalWrite(PIN_LED_VERM,  LOW);
  dht.begin();
  Wire.begin(21, 22);
  oled.begin();

  oled.clearBuffer();
  oled.setFont(u8g2_font_7x13B_tf);
  oled.drawStr(10, 28, "AstroShield");
  oled.setFont(u8g2_font_5x7_tf);
  oled.drawStr(18, 44, "FIAP GS 2025");
  oled.sendBuffer();

  conectarWifi();
  conectarMQTT();

  Serial.println("AstroShield iniciado.");
}

void loop() {
  unsigned long agora = millis();

  if (mqtt.connected()) {
    mqtt.loop();
  } else if (agora - tRecon >= 10000) {
    tRecon = agora;
    conectarMQTT();
  }

  if (agora - tLeitura >= 3000) {
    tLeitura = agora;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      tempAtual = t;
      umidAtual = h;
      char payload[80];
      snprintf(payload, sizeof(payload),
        "{\"temperatura\":%.1f,\"umidade\":%.1f,\"timestamp\":%lu}",
        tempAtual, umidAtual, agora);
      if (mqtt.connected()) mqtt.publish(TOPIC_TEMP, payload);
      Serial.printf("[PUB] %s -> %s\n", TOPIC_TEMP, payload);

      if (tempAtual > 40.0 && !emAlerta) {
        emAlerta = true;
        digitalWrite(PIN_LED_VERDE, LOW);
        char alerta[80];
        snprintf(alerta, sizeof(alerta),
          "{\"tipo\":\"temperatura\",\"valor\":%.1f,\"timestamp\":%lu}",
          tempAtual, agora);
        if (mqtt.connected()) mqtt.publish(TOPIC_ALERTA, alerta);
        Serial.printf("[PUB] %s -> %s\n", TOPIC_ALERTA, alerta);
      }
    }
  }

  bool botaoAtual = digitalRead(PIN_BOTAO);
  if (botaoAtual == LOW && botaoAnt == HIGH) {
    if (!emAlerta) {
      emAlerta = true;
      digitalWrite(PIN_LED_VERDE, LOW);
      char alerta[80];
      snprintf(alerta, sizeof(alerta),
        "{\"tipo\":\"clarao\",\"temperatura\":%.1f,\"timestamp\":%lu}",
        tempAtual, agora);
      if (mqtt.connected()) mqtt.publish(TOPIC_ALERTA, alerta);
      Serial.printf("[PUB] %s -> %s\n", TOPIC_ALERTA, alerta);
    } else {
      emAlerta  = false;
      ledPisca  = false;
      digitalWrite(PIN_LED_VERDE, HIGH);
      digitalWrite(PIN_LED_VERM,  LOW);
      Serial.println("[Sistema] Alerta resetado.");
    }
  }
  botaoAnt = botaoAtual;

  if (emAlerta && agora - tPisca >= 500) {
    tPisca   = agora;
    ledPisca = !ledPisca;
    digitalWrite(PIN_LED_VERM, ledPisca);
  }

  if (agora - tDisplay >= 1000) {
    tDisplay = agora;
    if (emAlerta) desenharTelaAlerta();
    else          desenharTelaStatus();
  }
}
