#include <Arduino.h>

namespace {
constexpr uint8_t kUserLedPin = 15;
constexpr unsigned long kHeartbeatIntervalMs = 1000;

bool ledOn = false;
unsigned long lastHeartbeatMs = 0;
}  // namespace

void setup() {
  Serial.begin(115200);
  pinMode(kUserLedPin, OUTPUT);
  digitalWrite(kUserLedPin, HIGH);

  delay(1200);
  Serial.println();
  Serial.println("Pocket Mew bench test online.");
  Serial.println("XIAO ESP32-C6 USB serial: OK");
}

void loop() {
  const unsigned long now = millis();
  if (now - lastHeartbeatMs >= kHeartbeatIntervalMs) {
    lastHeartbeatMs = now;
    ledOn = !ledOn;
    digitalWrite(kUserLedPin, ledOn ? LOW : HIGH);
    Serial.printf("heartbeat %lu ms\n", now);
  }
}
