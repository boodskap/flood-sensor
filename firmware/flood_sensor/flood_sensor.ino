// Solar flood sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a float switch at the end of a cable. It
// tells the home receiver or a LoRaWAN gateway when water has risen to the float, repeats that
// while the water stays, and tells when it has gone. It is a convenience and not a safety device.
// What counts as high water or as a broken cable is in float_watch.h. Sleeping, radio, LoRaWAN and
// settings are in sensor_node.h, which every sensor product shares.
#include "sensor_node.h"

#include "float_watch.h"

// The XIAO's D0 pin must be cut before the radio board goes on: see the README, Wiring.
constexpr uint8_t PIN_FLOAT = D0;        // the float's cable, through 1 k, with 100 nF to GND
constexpr uint8_t PIN_FLOAT_POWER = D6;  // feeds the float through 10 k, for a moment only

FloatWatch water;

uint16_t readFloatMv() {
  uint32_t sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(PIN_FLOAT);
  return static_cast<uint16_t>(sum * 3000 / (8 * 4096));  // 3.0 V reference, 12 bits
}

Float readFloat() {
  const uint16_t rest = readFloatMv();  // without power since the last look
  digitalWrite(PIN_FLOAT_POWER, HIGH);
  delay(10);  // the 100 nF and a long cable need about 5 ms
  const uint16_t mv = readFloatMv();
  // Back to 0 V: no current drains the battery or eats at a wet joint
  digitalWrite(PIN_FLOAT_POWER, LOW);
  return floatFrom(rest, mv);
}

void look() { water.look(readFloat(), millis()); }

void prepareSensor() {
  pinMode(PIN_FLOAT, INPUT);
  pinMode(PIN_FLOAT_POWER, OUTPUT);
  digitalWrite(PIN_FLOAT_POWER, LOW);
}

// sensor_node.h asks this every SLEEP_STEP_MS while the sensor sleeps.
bool reportNow() {
  look();
  return water.news() && readBatteryMv() >= BATTERY_STOP_MV;
}

void measure(sensorlink::Report& report, float) {
  look();
  water.sending();
  report.values.add(sensorlink::kWaterHigh, water.high());
  report.values.add(sensorlink::kSensorFault, water.fault());
  report.values.add(sensorlink::kCount, water.rises());
}

void reported(bool delivered) { water.sent(delivered); }

void setup() { beginNode(); }
void loop() { runNode(); }
