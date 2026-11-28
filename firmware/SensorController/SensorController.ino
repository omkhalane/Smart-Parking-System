// Arduino Uno R3 (ATmega328P) + two classic 5 V HC-SR04 modules.
#include <SoftwareSerial.h>
SoftwareSerial parkingLink(9, 8); // RX unused (leave D9 disconnected), TX D8
constexpr uint8_t TRIG[] = {2, 4};
constexpr uint8_t ECHO[] = {3, 5};
constexpr float OCCUPIED_CM[] = {15.0f, 15.0f};
constexpr float HYSTERESIS_CM = 3.0f;
enum State : uint8_t { UNKNOWN, EMPTY, OCCUPIED };
State stable[] = {UNKNOWN, UNKNOWN};
State candidate[] = {UNKNOWN, UNKNOWN};
uint8_t count[] = {0, 0};
const char* name(State s) {
  return s == EMPTY ? "Empty" : s == OCCUPIED ? "Occupied" : "Unknown";
}
float readDistance(uint8_t i) {
  digitalWrite(TRIG[i], LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG[i], HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG[i], LOW);
  unsigned long us = pulseIn(ECHO[i], HIGH, 25000UL);
  if (!us) return -1;
  float cm = us / 58.0f;
  return cm >= 2 && cm <= 400 ? cm : -1;
}
void updateBay(uint8_t i, float cm) {
  if (cm < 0) {
    stable[i] = candidate[i] = UNKNOWN;
    count[i] = 0;
    return;
  }
  State next = (stable[i] == OCCUPIED)
    ? (cm <= OCCUPIED_CM[i] + HYSTERESIS_CM ? OCCUPIED : EMPTY)
    : (cm <= OCCUPIED_CM[i] ? OCCUPIED : EMPTY);
  if (candidate[i] != next) { candidate[i] = next; count[i] = 1; }
  else if (count[i] < 3) ++count[i];
  if (count[i] >= 3) stable[i] = next;
}
void setup() {
  Serial.begin(9600);
  parkingLink.begin(9600);
  for (uint8_t i = 0; i < 2; ++i) {
    pinMode(TRIG[i], OUTPUT);
    digitalWrite(TRIG[i], LOW);
    pinMode(ECHO[i], INPUT);
  }
}
void loop() {
  float distance[2];
  for (uint8_t i = 0; i < 2; ++i) {
    distance[i] = readDistance(i);
    updateBay(i, distance[i]);
    delay(65); // stagger pings to limit acoustic interference
  }
  parkingLink.print("S1:"); parkingLink.print(name(stable[0]));
  parkingLink.print(";S2:"); parkingLink.println(name(stable[1]));
  Serial.print("Bay 1 cm: "); Serial.print(distance[0]);
  Serial.print(" / "); Serial.print(name(stable[0]));
  Serial.print(" | Bay 2 cm: "); Serial.print(distance[1]);
  Serial.print(" / "); Serial.println(name(stable[1]));
  delay(150);
}
