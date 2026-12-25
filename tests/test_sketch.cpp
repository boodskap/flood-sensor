// Runs the sketch itself against pretend water. Runs on a computer: tests/run.sh
#include <cstdio>

#include "flood_sensor.ino"

uint32_t fakeMs = 0, fakePoweredAt = 0;
bool fakePower = false;
uint16_t fakeBatteryMv = 4000;

enum Cable { kWhole, kCut, kShorted };
static Cable cable = kWhole;
static bool afloat = false;
static bool pinNotCut = false;  // the radio board's 10 k from D0 to 3.3 V is still connected
static double supply = 3.3, top = 10000, series = 2200, across = 10000, wetJoint = 0;
int fakeFloatReading() {
  double low = series + (afloat ? across : 0);
  if (wetJoint > 0) low = low * wetJoint / (low + wetJoint);
  // Conductances, in 1/ohm. The input itself takes no current, so 1 k matters only with the pull-up
  const double cableG = cable == kCut ? 0 : cable == kShorted ? 1e3 : 1 / low;
  const double pullG = pinNotCut ? 1 / (10000.0 + 1000) : 0;
  const double atCable = supply * ((fakePower ? 1 / top : 0) + pullG) / (1 / top + pullG + cableG);
  const double volts = pinNotCut ? atCable + (supply - atCable) / 11 : atCable;
  const int raw = static_cast<int>(volts / 3.0 * 4096);
  return raw > 4095 ? 4095 : raw;
}

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

static bool receiverThere = true;
static int early = 0;
static sensorlink::Report last;
static void round() {
  last = sensorlink::Report();
  measure(last, 25);
  delay(400);  // the radio
  reported(receiverThere);
}
// Sleeps as sensor_node.h does, and sends an early report at once.
static void sleepMs(uint32_t ms) {
  const uint32_t start = millis();
  while (millis() - start < ms) {
    if (reportNow()) {
      early++;
      round();
    }
    CHECK(!fakePower);  // never left on: it would drain the battery
    delay(SLEEP_STEP_MS);
  }
}
static bool says(bool high, bool fault, int count) {
  return last.values.count == 3 && last.values.list[0].code == sensorlink::kWaterHigh && last.values.get(sensorlink::kWaterHigh, -1) == high &&
         last.values.get(sensorlink::kSensorFault, -1) == fault && last.values.get(sensorlink::kCount, -1) == count;
}

int main() {
  CHECK(PRODUCT == sensorlink::kFloodProduct);
  setup();
  round();
  CHECK(says(false, false, 0));
  sleepMs(3600000);
  CHECK(early == 0);

  // Water rises: told once after ten seconds, and again every ten minutes while it stays
  afloat = true;
  sleepMs(8000);
  CHECK(early == 0);
  sleepMs(6000);
  CHECK(early == 1 && says(true, false, 1));
  sleepMs(3600000);
  CHECK(early >= 6 && early <= 7 && says(true, false, 1));

  // It sinks: told after five minutes, once
  early = 0;
  afloat = false;
  sleepMs(4 * 60000);
  CHECK(early == 0 || says(true, false, 1));
  sleepMs(2 * 60000);
  CHECK(says(false, false, 1));
  early = 0;
  sleepMs(3600000);
  CHECK(early == 0);

  // A splash is no flood, also when it comes again and again
  for (int i = 0; i < 200; i++) {
    afloat = true;
    sleepMs(4000);
    afloat = false;
    sleepMs(8000);
  }
  CHECK(early == 0);

  // Waves around the float: up most of the time is high water, and it does not flicker
  for (int i = 0; i < 200; i++) {
    afloat = true;
    sleepMs(8000);
    afloat = false;
    sleepMs(4000);
  }
  CHECK(says(true, false, 2));
  sleepMs(6 * 60000);
  CHECK(says(false, false, 2));

  // A cut cable is a fault and not a flood. Mended, it is told as well
  early = 0;
  cable = kCut;
  sleepMs(20000);
  CHECK(early == 0);
  sleepMs(20000);
  CHECK(early == 1 && says(false, true, 2));
  cable = kWhole;
  sleepMs(40000);
  CHECK(early == 2 && says(false, false, 2));
  cable = kShorted;
  sleepMs(40000);
  CHECK(early == 3 && says(false, true, 2));
  cable = kWhole;
  sleepMs(40000);

  // The flood tears the cable away: the water still counts as high
  afloat = true;
  sleepMs(20000);
  cable = kCut;
  sleepMs(3600000);
  CHECK(says(true, true, 3));
  cable = kWhole;
  afloat = false;
  sleepMs(7 * 60000);
  CHECK(says(false, false, 3));

  // Water that came and went while the receiver was off shows in the count
  receiverThere = false;
  afloat = true;
  sleepMs(60000);
  afloat = false;
  sleepMs(10 * 60000);
  receiverThere = true;
  sleepMs(4000);
  CHECK(says(false, false, 4));

  // The board's clock goes back to 0 at 4194303999 ms: no false flood, and a real one is found
  early = 0;
  fakeMs = 4194300000u;
  sleepMs(3000);
  fakeMs = 0;
  sleepMs(60000);
  CHECK(early == 0);
  afloat = true;
  sleepMs(16000);
  CHECK(early == 1 && says(true, false, 5));

  // An empty battery sends nothing
  fakeBatteryMv = 3200;
  early = 0;
  sleepMs(3600000);
  CHECK(early == 0);
  fakeBatteryMv = 4000;
  sleepMs(4000);
  CHECK(early == 1);

  // Worst 5 % resistors and a supply between 2.9 and 3.4 V
  for (int i = 0; i < 16; i++) {
    top = 10000 * (i & 1 ? 1.05 : 0.95);
    series = 2200 * (i & 2 ? 1.05 : 0.95);
    across = 10000 * (i & 4 ? 1.05 : 0.95);
    supply = i & 8 ? 3.4 : 2.9;
    afloat = false;
    CHECK(readFloat() == Float::kDown);
    afloat = true;
    CHECK(readFloat() == Float::kUp);
    cable = kCut;
    CHECK(readFloat() == Float::kFault);
    cable = kShorted;
    CHECK(readFloat() == Float::kFault);
    cable = kWhole;
  }
  // The D0 pin was not cut: a fault in every state, never "all is well" and never a flood
  for (int i = 0; i < 128; i++) {
    top = 10000 * (i & 1 ? 1.05 : 0.95);
    series = 2200 * (i & 2 ? 1.05 : 0.95);
    across = 10000 * (i & 4 ? 1.05 : 0.95);
    supply = i & 8 ? 3.4 : 2.9;
    afloat = i & 16;
    cable = i < 32 ? kWhole : i < 64 ? kCut : kShorted;
    pinNotCut = true;
    CHECK(readFloat() == Float::kFault);
    pinNotCut = false;
  }
  cable = kWhole;
  top = across = 10000;
  series = 2200;
  supply = 3.3;

  afloat = false;
  fakeMs += 60000;
  sleepMs(10 * 60000);
  CHECK(!water.fault());
  pinNotCut = true;
  sleepMs(40000);
  CHECK(water.fault() && !water.high());
  pinNotCut = false;
  sleepMs(40000);
  CHECK(!water.fault());

  // How wet may the joint be before high water goes unseen? For the README
  afloat = true;
  double least = 0;
  for (wetJoint = 50000; wetJoint > 1000; wetJoint -= 100)
    if (readFloat() == Float::kUp) least = wetJoint;
  std::printf("High water is still seen with %.1f kOhm of water across the joint\n", least / 1000);
  CHECK(least < 12000);

  std::printf(failures ? "%d checks failed\n" : "All flood sensor checks passed\n", failures);
  return failures != 0;
}
