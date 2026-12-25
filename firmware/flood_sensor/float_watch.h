// Watches a float switch at the end of a long cable, with two resistors beside the switch. They
// make four different voltages, so that a cut or shorted cable is told apart from high water:
//
//   3.3 V (from a pin) - 10 k - input - cable - 2.2 k - switch, with 10 k across it - GND
//
//   float down, switch closed   2.2 k    about 0.6 V
//   float up, switch open       12.2 k   about 1.8 V
//   cable cut                   nothing  3.3 V, which reads as the highest value
//   cable shorted               0        0 V
//
// While the pin gives no power, the input must read 0 V. The radio board has a 10 k resistor from D0
// to 3.3 V. If the XIAO's D0 pin was not cut before the boards were joined, that resistor shifts all
// four voltages: a shorted cable would look like low water, and low water like a flood. It also
// leaves 0.26 V or more on the input without power, and that is how the mistake is noticed.
//
// It uses no Arduino code, so it can also be tested on a computer. Times are millis(), and only
// differences are used.
#pragma once
#include <stdint.h>

enum class Float : uint8_t { kDown, kUp, kFault };

// The limits are far from the four voltages, which leaves room for 5 % resistors, a wet connector
// and a supply that sinks a little with the battery.
// `restMv` is the input without power, and `mv` with it.
constexpr uint16_t kMostRestMv = 150;
inline Float floatFrom(uint16_t restMv, uint16_t mv) {
  if (restMv > kMostRestMv) return Float::kFault;
  if (mv < 250 || mv > 2500) return Float::kFault;
  return mv < 1150 ? Float::kDown : Float::kUp;
}

class FloatWatch {
 public:
  // Waves and a splash lift the float for a moment, so it has to be up for ten seconds in all.
  // Time that it is down counts back.
  static constexpr uint32_t kRiseMs = 10000;
  // The water counts as gone when the float has stayed down for five minutes.
  static constexpr uint32_t kFallMs = 5 * 60000UL;
  static constexpr uint32_t kFaultMs = 30000;
  // While the water is high, a report goes out this often, so that nobody has to wonder whether
  // the last one is still true.
  static constexpr uint32_t kRepeatMs = 10 * 60000UL;

  void look(Float now, uint32_t ms) {
    // The time since the last look counts for what that look saw. A step is never longer than a
    // radio round. The limit is for the jump that the board's clock makes every seven weeks.
    uint32_t step = started_ ? ms - lookedAt_ : 0;
    if (step > kLongestStep) step = kLongestStep;
    switch (started_ ? before_ : now) {
      case Float::kUp:
        up_ = up_ + step < kRiseMs ? up_ + step : kRiseMs;
        down_ = 0;
        break;
      case Float::kDown:
        up_ = up_ > step ? up_ - step : 0;
        if (down_ < kFallMs) down_ += step;
        break;
      case Float::kFault:
        break;  // nothing is known about the water, so what was known stays
    }
    if ((now == Float::kFault) != (before_ == Float::kFault) || !started_) same_ = 0;
    else if (same_ < kFaultMs) same_ += step;
    if (same_ >= kFaultMs) state_.fault = now == Float::kFault;

    if (!state_.high && now == Float::kUp && up_ >= kRiseMs) {
      state_.high = true;
      state_.rises++;
    } else if (state_.high && now == Float::kDown && down_ >= kFallMs) {
      state_.high = false;
      up_ = 0;
    }
    sinceTold_ = sinceTold_ < kRepeatMs ? sinceTold_ + step : kRepeatMs;
    before_ = now;
    lookedAt_ = ms;
    started_ = true;
  }

  bool high() const { return state_.high; }
  bool fault() const { return state_.fault; }
  uint32_t rises() const { return state_.rises; }  // since power-up

  // True while the receiver has not heard the latest, and every ten minutes while the water is high.
  bool news() const { return !(state_ == told_) || (state_.high && sinceTold_ >= kRepeatMs); }

  // Call sending() when a report is made up, and sent() when it is known whether it arrived.
  void sending() { onItsWay_ = state_; }
  void sent(bool arrived) {
    if (!arrived) return;
    told_ = onItsWay_;
    sinceTold_ = 0;
  }

 private:
  static constexpr uint32_t kLongestStep = 60000;

  struct State {
    bool high = false, fault = false;
    uint32_t rises = 0;
    bool operator==(const State& o) const { return high == o.high && fault == o.fault && rises == o.rises; }
  };
  State state_, onItsWay_, told_;
  Float before_ = Float::kDown;
  bool started_ = false;
  uint32_t lookedAt_ = 0, up_ = 0, down_ = 0, same_ = 0, sinceTold_ = 0;
};
