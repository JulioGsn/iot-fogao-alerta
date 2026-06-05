#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <secrets.h>

// Configurações de Pinos
#define PIN_TRIG 5
#define PIN_ECHO 18
#define PIN_DHT 19
#define DHTTYPE DHT22

DHT dht(PIN_DHT, DHTTYPE);

// Configurações do Wi-Fi e MQTT (Mude o IP para o do seu PC se usar o Broker local)
const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "ec2-54-20-80-213.sa-east-1.compute.amazonaws.com";
const char* mqtt_user = MQTT_USER;
const char* mqtt_pass = MQTT_PASS;

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Tentando conexão MQTT na AWS...");
    String clientId = "ESP32-FogaoSeguro-";
    clientId += String(random(0xffff), HEX);
    
    // ALTERE ESTA LINHA ABAIXO PARA ENVIAR O USUÁRIO E A SENHA:
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("CONECTADO AO BROKER DA AWS!");
    } else {
      Serial.print("Falhou, erro código = ");
      Serial.print(client.state());
      Serial.println(" Tentando novamente em 5 segundos...");
      delay(5000);
    }
  }
}

void setup() {
  // 1. Inicia a Serial primeiro de tudo
  Serial.begin(115200);
  delay(1000); 
  Serial.println("\n--- CHIP LIGADO ---");
  Serial.println("oi");

  // 2. Configura os pinos antes de ativar as funções pesadas
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);

  // 3. Ativa o Wi-Fi e o MQTT
  setup_wifi();
  client.setServer(mqtt_server, 1883);

  // 4. Ativa o DHT por último
  dht.begin();
  Serial.println("Setup concluído com sucesso!");
}

float lerDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  long duracao = pulseIn(PIN_ECHO, HIGH);
  return duracao * 0.034 / 2; // Converte para centímetros
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  static unsigned long tempoAnterior = 0;
  if (millis() - tempoAnterior > 5000) { // Verifica a cada 5 segundos
    tempoAnterior = millis();

    float distancia = lerDistancia();
    float temperatura = dht.readTemperature();

    // Lógica de detecção:
    // Se a distância for menor que 20cm, tem algo no fogão.
    // Se a temperatura passar de 40°C, o fogo está aceso.
    bool temPanela = (distancia < 20);
    bool fogoAceso = (temperatura > 40);

    String mensagem = "";

    if (temPanela && fogoAceso) {
      mensagem = "ALERTA: Panela detectada no fogo aceso!";
    } else if (!temPanela && fogoAceso) {
      mensagem = "PERIGO: Fogo aceso SEM panela!";
    } else if (temPanela && !fogoAceso) {
      mensagem = "Panela no fogão, mas o fogo está desligado.";
    } else {
      mensagem = "Fogão seguro e vazio.";
    }

    Serial.println(mensagem);
    // Envia o status para o Broker MQTT
    client.publish("minhacasa/fogao/status", mensagem.c_str());
  }
}
