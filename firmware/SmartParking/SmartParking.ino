#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "config.h"
#include "dashboard.h"

ESP8266WebServer server(80);
String slot1 = "Unknown", slot2 = "Unknown";
char frame[64];
size_t used = 0;
bool overflow = false, received = false;
unsigned long lastReading = 0, lastReconnect = 0;

void parseFrame() {
  frame[used] = '\0';
  String input(frame);
  input.trim();
  int separator = input.indexOf(";S2:");
  if (!input.startsWith("S1:") || separator < 3) return;
  String a = input.substring(3, separator);
  String b = input.substring(separator + 4);
  if ((a != "Empty" && a != "Occupied") || (b != "Empty" && b != "Occupied")) return;
  slot1 = a; slot2 = b; received = true; lastReading = millis();
}

void setup() {
  Serial.begin(9600);
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", DASHBOARD); });
  server.on("/status", HTTP_GET, []() {
    bool fresh = received && millis() - lastReading < 5000;
    if (!fresh) received = false;
    server.sendHeader("Cache-Control", "no-store");
    String json = String("{\"slot1\":\"") + (fresh ? slot1 : "Unknown") + "\",\"slot2\":\"" + (fresh ? slot2 : "Unknown") + "\"}";
    server.send(200, "application/json", json);
  });
  server.begin();
}
void loop() {
  static bool announced = false;
  if (WiFi.status() == WL_CONNECTED) {
    if (!announced) { Serial.println(WiFi.localIP()); announced = true; }
    server.handleClient();
  } else {
    announced = false;
    if (millis() - lastReconnect >= 15000) { lastReconnect = millis(); WiFi.reconnect(); }
  }
  if (received && millis() - lastReading >= 5000) received = false;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      if (!overflow) parseFrame();
      used = 0; overflow = false;
    } else if (!overflow) {
      if (used < sizeof(frame)-1) frame[used++] = c;
      else overflow = true;
    }
  }
  yield();
}
