#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include "sensor_packet.h"

// Receiver for every SensorPacket sender. Per packet it prints:
//   H,seq,ms,raw,value         for the Python program (skips lines starting with '>')
//   >hand.raw:... etc.         for Teleplot (plots only lines starting with '>')

void onRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len != sizeof(SensorPacket)) return;  // not ours, or a mismatched firmware
  SensorPacket p;
  memcpy(&p, data, sizeof(p));
  const char *n = sensorName(p.sensor);
  Serial.printf("%c,%lu,%lu,%ld,%.4f\n", p.sensor, (unsigned long)p.seq, (unsigned long)p.ms, (long)p.raw, p.value);
  
  // Teleoplot format: >name.raw, >name.value, >name.low, >name.high
  Serial.printf(">%s.raw:%ld\n>%s.value:%.3f\n>%s.low:%ld\n>%s.high:%ld\n",
                n, (long)p.raw, n, p.value, n, (long)p.low, n, (long)p.high);
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) Serial.println("esp_now_init failed");
  esp_now_register_recv_cb(onRecv);
}

void loop() {}
