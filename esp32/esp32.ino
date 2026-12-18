/*
  Pool monitor dashboard, hosted by the ESP32.

  The ESP32 opens its own Wi-Fi network. Join it, then open the page.
    Wi-Fi name: PoolMonitor
    Password:   pool1234
    Page:       http://192.168.4.1

  Wiring from the Arduino Nano (9600 baud):
    Nano D5  -> 1k -> GPIO 16, and 2k from GPIO 16 to GND
    GPIO 17 -> Nano D6
    GND -> GND

  Board: ESP32 Dev Module
  Serial Monitor: 115200 baud

  Line from the Nano:
    DATA,<orp mV>,<pH>,<turbidity NTU>,<temp C>
*/

#include <WiFi.h>
#include <WebServer.h>

const char* AP_SSID = "PoolMonitor";
const char* AP_PASS = "pool1234";

WebServer server(80);

float orpMv = 0;
float phValue = 0;
float turbNtu = 0;
float tempC = 0;
bool hasTemp = false;
bool hasData = false;
unsigned long lastRxMs = 0;

char lineBuf[96];
uint8_t lineLen = 0;

void parseLine(const char* line);
void handleRoot();
void handleData();
void readNano();

#include "dashboard.h"


void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, 16, 17);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();

  Serial.println();
  Serial.print(F("Wi-Fi: "));
  Serial.println(AP_SSID);
  Serial.print(F("Password: "));
  Serial.println(AP_PASS);
  Serial.print(F("Open http://"));
  Serial.println(WiFi.softAPIP());
}

void loop() {
  readNano();
  server.handleClient();
}

void readNano() {
  while (Serial2.available()) {
    char c = Serial2.read();
    if (c == '\n') {
      lineBuf[lineLen] = '\0';
      if (lineLen > 0) {
        parseLine(lineBuf);
      }
      lineLen = 0;
    } else if (c != '\r' && lineLen < sizeof(lineBuf) - 1) {
      lineBuf[lineLen++] = c;
    }
  }
}

void parseLine(const char* line) {
  if (strncmp(line, "DATA,", 5) != 0) {
    return;
  }

  float orp = 0;
  float ph = 0;
  float turb = 0;
  char tempField[16] = {0};
  if (sscanf(line, "DATA,%f,%f,%f,%15s", &orp, &ph, &turb, tempField) != 4) {
    return;
  }

  orpMv = orp;
  phValue = ph;
  turbNtu = turb;
  if (strcmp(tempField, "nan") == 0) {
    hasTemp = false;
  } else {
    tempC = atof(tempField);
    hasTemp = true;
  }
  hasData = true;
  lastRxMs = millis();
  Serial.println(line);
}

void handleRoot() {
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html", PAGE);
}

void handleData() {
  bool fresh = hasData && (millis() - lastRxMs < 10000);
  String json = "{";
  json += "\"ok\":";
  json += fresh ? "true" : "false";
  json += ",\"orp\":" + String(orpMv, 0);
  json += ",\"ph\":" + String(phValue, 2);
  json += ",\"turb\":" + String(turbNtu, 1);
  json += ",\"temp\":";
  json += hasTemp ? String(tempC, 1) : "null";
  json += ",\"age\":";
  json += String(hasData ? (millis() - lastRxMs) / 1000 : 999);
  json += "}";
  server.send(200, "application/json", json);
}
