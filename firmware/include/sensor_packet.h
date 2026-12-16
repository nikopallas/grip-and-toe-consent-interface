#pragma once
#include <stdint.h>

// One ESP-NOW message = one sensor reading. Shared by every sender and the receiver.
// To add a sensor: give it an id here and a name in sensorName().
// The id is also the line prefix the receiver prints for the PC (H,seq,ms,raw,value).
enum SensorId : uint8_t {
  SENSOR_HAND = 'H',  // grip force, load cell + HX711
  SENSOR_TOE = 'T',   // flex sensor
};

struct __attribute__((packed)) SensorPacket {
  uint8_t sensor;  // SensorId
  uint32_t seq;    // +1 per packet per sender, a jump = lost packets
  uint32_t ms;     // sender millis() at the reading
  int32_t raw;     // unfiltered reading (HX711 needs 24 bit, so int32)
  float value;     // smoothed + auto-calibrated 0..1, for quick prototyping only
  int32_t low;     // current calibration: raw at value 0
  int32_t high;    // current calibration: raw at value 1
};

inline const char *sensorName(uint8_t id) {
  switch (id) {
    case SENSOR_HAND: return "hand";
    case SENSOR_TOE: return "toe";
    default: return "unknown";
  }
}

// ponytail: broadcast, no MAC pairing; any receiver in range gets every packet
inline uint8_t BROADCAST_ADDR[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
