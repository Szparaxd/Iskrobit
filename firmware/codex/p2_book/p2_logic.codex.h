#ifndef ISKROBIT_P2_LOGIC_CODEX_H
#define ISKROBIT_P2_LOGIC_CODEX_H

#include <stdint.h>

namespace p2 {

constexpr uint8_t ChannelCount = 5;
constexpr uint8_t ButtonA = 2;
constexpr uint8_t ButtonB = 1;
constexpr uint32_t ScanMs = 20;
constexpr uint32_t StableMs = 60;
constexpr uint32_t MaxScanGapMs = 2 * ScanMs;
constexpr uint32_t DebounceMs = 20;

enum Coverage : uint8_t { Unknown, Uncovered, Covered };
enum class BothButtons : uint8_t { Hold, Reset };

struct Threshold {
  int16_t low;
  int16_t high;
};

inline int16_t difference(uint16_t off1, uint16_t on, uint16_t off2) {
  return static_cast<int16_t>((off1 + off2 + 1) / 2) - static_cast<int16_t>(on);
}

inline bool sampleUsable(uint16_t off1, uint16_t on, uint16_t off2, uint16_t maxDrift) {
  const uint16_t drift = off1 >= off2 ? off1 - off2 : off2 - off1;
  return off1 > 8 && on > 8 && off2 > 8 && off1 < 1005 && on < 1005 &&
         off2 < 1005 && drift <= maxDrift;
}

class Channel {
 public:
  Coverage update(int16_t delta, Threshold threshold, bool coverIncreasesDelta, bool usable) {
    if (!usable || threshold.low >= threshold.high) {
      coverage_ = Unknown;
    } else if (delta <= threshold.low) {
      coverage_ = coverIncreasesDelta ? Uncovered : Covered;
    } else if (delta >= threshold.high) {
      coverage_ = coverIncreasesDelta ? Covered : Uncovered;
    }
    return coverage_;
  }

  void reset() { coverage_ = Unknown; }

 private:
  Coverage coverage_ = Unknown;
};

// Bit 0 represents S1, the sensor at the top of the right-hand rail.
inline uint8_t decode(uint8_t mask) {
  switch (mask) {
    case 31: return 1;
    case 30: return 2;
    case 28: return 3;
    case 24: return 4;
    case 16: return 5;
    case 0: return 6;
    default: return 0;
  }
}

inline bool evaluate(uint8_t position, uint8_t buttons) {
  const bool a = (buttons & ButtonA) != 0;
  const bool b = (buttons & ButtonB) != 0;
  switch (position) {
    case 1: return a;
    case 2: return !a;
    case 3: return a && b;
    case 4: return a || b;
    case 5: return a != b;
    default: return false;
  }
}

class Book {
 public:
  Book(BothButtons bothButtons, uint32_t idleMs) : bothButtons_(bothButtons), idleMs_(idleMs) {}

  void scan(uint32_t now, uint8_t mask, bool allKnown) {
    const uint8_t next = allKnown ? decode(mask) : 0;
    if (next == 0) {
      candidate_ = 0;
      invalidate();
      return;
    }
    if (next != candidate_ || now - lastScan_ > MaxScanGapMs) {
      candidate_ = next;
      firstScan_ = now;
      count_ = 0;
      invalidate();
    }
    lastScan_ = now;
    if (count_ < 4) ++count_;
    if (position_ == 0 && count_ == 4 && now - firstScan_ >= StableMs) {
      position_ = next;
      if (next != lastPosition_) {
        lastActivity_ = now;
        awake_ = true;
      }
      lastPosition_ = next;
      latchArmed_ = rawButtons_ == 0 && buttons_ == 0;
    }
  }

  bool tick(uint32_t now, uint8_t rawButtons, bool coverOpen) {
    if (!coverOpen) {
      candidate_ = 0;
      lastPosition_ = 0;
      awake_ = false;
      invalidate();
    }
    if (rawButtons != rawButtons_) {
      rawButtons_ = rawButtons;
      rawChanged_ = now;
    }
    if (rawButtons_ != buttons_ && now - rawChanged_ >= DebounceMs) {
      buttons_ = rawButtons_;
      if (coverOpen) {
        awake_ = true;
        lastActivity_ = now;
        if (position_ == 6) updateLatch();
      }
    }
    if (now - lastActivity_ >= idleMs_) awake_ = false;
    return awake_ && (position_ == 6 ? latch_ : evaluate(position_, buttons_));
  }

  uint8_t position() const { return position_; }

 private:
  void invalidate() {
    position_ = 0;
    latchArmed_ = false;
    latch_ = false;
  }

  void updateLatch() {
    if (buttons_ == 0) latchArmed_ = true;
    if (!latchArmed_) return;
    if (buttons_ == ButtonA) latch_ = true;
    if (buttons_ == ButtonB ||
        (buttons_ == (ButtonA | ButtonB) && bothButtons_ == BothButtons::Reset)) latch_ = false;
  }

  BothButtons bothButtons_;
  uint32_t idleMs_;
  uint32_t rawChanged_ = 0;
  uint32_t lastActivity_ = 0;
  uint32_t firstScan_ = 0;
  uint32_t lastScan_ = 0;
  uint8_t position_ = 0;
  uint8_t lastPosition_ = 0;
  uint8_t candidate_ = 0;
  uint8_t count_ = 0;
  uint8_t rawButtons_ = 0;
  uint8_t buttons_ = 0;
  bool awake_ = false;
  bool latchArmed_ = false;
  bool latch_ = false;
};

}  // namespace p2

#endif
