#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include "sensor_packet.h"

const int FLEX = A0;  // D0 = GPIO2, divider: flex to GND, 47k to 3V3

// Starting calibration; it adapts at runtime (see loop).
float flat = 2900;
float bent = 2148;
const float ALPHA = 0.1;         // smoothing, 1 = none, lower = smoother (20 Hz samples)
const uint32_t HOLD_MS = 2000;   // out of range this long -> move flat/bent to the reading

float smooth;
bool first = true;
uint32_t inRangeAt = 0;
uint32_t seq = 0;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) Serial.println("esp_now_init failed");
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BROADCAST_ADDR, 6);
  esp_now_add_peer(&peer);
}

void loop() {
  int raw = analogRead(FLEX);
  // Near the ADC limits = short or open circuit: value holds, the range stays, raw still shows the fault.
  const bool valid = raw > 500 && raw < 3995;  // the sensor itself only reaches ~2000..3050; dropouts spike up to ~375
  if (valid) {
    smooth = first ? raw : smooth + ALPHA * (raw - smooth);
    first = false;
  }

  // Auto-recalibration: if the smoothed reading stays past flat or bent for HOLD_MS, that end follows it.
  float bend = (smooth - flat) / (bent - flat);  // 0 = flat, 1 = bent
  if (!valid || (bend >= 0 && bend <= 1)) inRangeAt = millis();
  else if (millis() - inRangeAt > HOLD_MS) (bend < 0 ? flat : bent) = smooth;
  bend = constrain(bend, 0.0f, 1.0f);

  SensorPacket p = {SENSOR_TOE, seq++, millis(), raw, bend, (int32_t)flat, (int32_t)bent};
  esp_now_send(BROADCAST_ADDR, (uint8_t *)&p, sizeof(p));

  // Teleplot format: >name:value, one line per series
  Serial.printf(">raw:%d\n>bend:%.3f\n>flat:%.0f\n>bent:%.0f\n", raw, bend, flat, bent);
  delay(50);
}
