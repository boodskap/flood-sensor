// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, D0 = 0, D6 = 6 };
extern uint32_t fakeMs;
extern bool fakePower;            // the pin that feeds the float
extern uint32_t fakePoweredAt;
int fakeFloatReading();           // what the converter gives once the voltage has settled, with or without power
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t pin, uint8_t level) {
  if (pin != D6) return;
  if (level == HIGH && !fakePower) fakePoweredAt = fakeMs;
  fakePower = level == HIGH;
}
inline int analogRead(uint8_t pin) { return pin == D0 && (!fakePower || fakeMs - fakePoweredAt >= 5) ? fakeFloatReading() : 0; }
