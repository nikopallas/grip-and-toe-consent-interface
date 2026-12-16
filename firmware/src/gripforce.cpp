#include <Arduino.h>
#include <HX711.h>
#include <WiFi.h>
#include <esp_now.h>
#include "sensor_packet.h"

const int DT = D2;   // GPIO4
const int SCK_PIN = D3;  // GPIO5

// Raw HX711 counts from the 11-03 protoboard recordings: relaxed ~49.5k (drifts ~500/min),
// hard squeeze ~470k. Squeezing raises raw. The real calibration happens on the PC;
// this "half-smart" force is for quick prototyping and adapts at runtime (see loop).
// Serial: 'z' = current grip is "0", 'm' = current grip is "1" (not saved).
float rest = 49500;
float full = 470000;
const float ALPHA = 0.1;         // smoothing, 1 = none, lower = smoother (~10 Hz samples)
const float DEADZONE = 0.01;     // below this force reads 0 (hides the dip after hard squeezes)
const float ZERO_FOLLOW = 0.01;  // per sample in the dead zone rest moves this much toward the reading (~10 s at 10 Hz)
const uint32_t HOLD_MS = 2000;   // above full this long -> full moves to the reading

HX711 scale;
float smooth;
bool first = true;
uint32_t belowFullAt = 0;
uint32_t seq = 0;

void setup() {
  Serial.begin(115200);
  scale.begin(DT, SCK_PIN);
  if (!scale.wait_ready_timeout(2000)) Serial.println("HX711 not found, check wiring");
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) Serial.println("esp_now_init failed");
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BROADCAST_ADDR, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  if (scale.is_ready()) {
    int32_t raw = scale.read();
    smooth = first ? raw : smooth + ALPHA * (raw - smooth);
    first = false;

    float force = (smooth - rest) / (full - rest);
    // Auto-zero: near rest (or below it), rest slowly follows the reading. Covers drift and the post-squeeze dip.
    if (force < DEADZONE) rest += ZERO_FOLLOW * (smooth - rest);
    // Range widening: squeezing harder than full for HOLD_MS moves full there (same rule as flex.cpp).
    if (force <= 1) belowFullAt = millis();
    else if (millis() - belowFullAt > HOLD_MS) full = smooth;
    force = force < DEADZONE ? 0 : constrain(force, 0.0f, 1.0f);

    SensorPacket p = {SENSOR_HAND, seq++, millis(), raw, force, (int32_t)rest, (int32_t)full};
    esp_now_send(BROADCAST_ADDR, (uint8_t *)&p, sizeof(p));

    // Teleplot format: >name:value, one line per series
    Serial.printf(">raw:%ld\n>force:%.3f\n>rest:%.0f\n>full:%.0f\n", (long)raw, force, rest, full);
  }
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'z') rest = smooth;
    if (c == 'm') full = smooth;
  }
  delay(5);  // HX711 delivers every 100 ms (10 Hz) or 12.5 ms (80 Hz); poll faster than that
}
