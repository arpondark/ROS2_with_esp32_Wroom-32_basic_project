#include <WiFi.h>
#include <WiFiUdp.h>
#include "DHT.h"

// --------- USER CONFIG ---------
const char* WIFI_SSID     = "ARPON"; //your WiFi SSID
const char* WIFI_PASSWORD = "your pass";

// Static IP configuration
IPAddress local_IP(192, 168, 1, 110);        // <-- STATIC IP
IPAddress gateway(192, 168, 1, 1);           // Router gateway
IPAddress subnet(255, 255, 255, 0);          // Subnet mask
IPAddress dns(192, 168, 1, 1);               // DNS server

// ESP32 LED and DHT
const int LED_PIN = 2;
#define DHTPIN 4
#define DHTTYPE DHT11

// Network
const char* ORANGE_PI_IP = "192.168.1.103";

// UDP ports
const int UDP_LED_PORT = 6000;
const int UDP_DHT_TARGET_PORT = 6001;

// DHT
DHT dht(DHTPIN, DHTTYPE);

// UDP
WiFiUDP Udp;
unsigned int localUdpPort = UDP_LED_PORT;

char incomingPacket[255];

// Timing for DHT data send
unsigned long lastDhtSend = 0;
const unsigned long DHT_SEND_INTERVAL_MS = 2000;

void connectWiFi() {
  Serial.println("Configuring static IP...");

  if (!WiFi.config(local_IP, gateway, subnet, dns)) {
    Serial.println("Static IP setup failed!");
  } else {
    Serial.println("Static IP configured.");
  }

  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("ESP32 IP address: ");
  Serial.println(WiFi.localIP());
}

void handleUdpCommand() {
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    int len = Udp.read(incomingPacket, 254);
    if (len > 0) incomingPacket[len] = '\0';

    Serial.print("Received UDP: ");
    Serial.println(incomingPacket);

    if (strncmp(incomingPacket, "LED:", 4) == 0) {
      char state = incomingPacket[4];
      if (state == '1') {
        digitalWrite(LED_PIN, HIGH);
        Serial.println("LED ON");
      } else if (state == '0') {
        digitalWrite(LED_PIN, LOW);
        Serial.println("LED OFF");
      }
    }
  }
}

void sendDhtData() {
  unsigned long now = millis();
  if (now - lastDhtSend < DHT_SEND_INTERVAL_MS) return;

  lastDhtSend = now;

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read DHT!");
    return;
  }

  char buffer[64];
  snprintf(buffer, sizeof(buffer), "DHT:%.2f,%.2f", t, h);

  Serial.print("Sending DHT: ");
  Serial.println(buffer);

  IPAddress targetIP;
  targetIP.fromString(ORANGE_PI_IP);

  Udp.beginPacket(targetIP, UDP_DHT_TARGET_PORT);
  Udp.print(buffer);
  Udp.endPacket();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();
  connectWiFi();

  Udp.begin(localUdpPort);
  Serial.print("Listening on UDP port ");
  Serial.println(localUdpPort);
}

void loop() {
  handleUdpCommand();
  sendDhtData();
}
