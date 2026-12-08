#include "../../firmware/codex/p2_book/p2_logic.codex.h"

#include <cassert>
#include <cstdio>

using namespace p2;

static void checkMasksAndGates() {
  for (uint8_t mask = 0; mask < 32; ++mask) {
    uint8_t expected = 0;
    const uint8_t codes[] = {31, 30, 28, 24, 16, 0};
    for (uint8_t i = 0; i < 6; ++i) {
      if (codes[i] == mask) expected = i + 1;
    }
    assert(decode(mask) == expected);
  }
  assert(decode(0xff) == 0);
  const bool outputs[][4] = {
      {0, 0, 1, 1}, {1, 1, 0, 0}, {0, 0, 0, 1},
      {0, 1, 1, 1}, {0, 1, 1, 0},
  };
  for (uint8_t page = 1; page <= 5; ++page) {
    for (uint8_t buttons = 0; buttons < 4; ++buttons) {
      assert(evaluate(page, buttons) == outputs[page - 1][buttons]);
    }
  }
}

static void checkOptics() {
  assert(difference(501, 470, 502) == 32);
  assert(difference(500, 530, 500) == -30);
  assert(!sampleUsable(1023, 900, 920, 12));
  assert(!sampleUsable(900, 7, 910, 12));
  assert(!sampleUsable(900, 800, 914, 12));
  assert(sampleUsable(900, 800, 912, 12));
  Channel sensor;
  const Threshold limits{20, 40};
  assert(sensor.update(31, limits, true, true) == Unknown);
  assert(sensor.update(20, limits, true, true) == Uncovered);
  assert(sensor.update(39, limits, true, true) == Uncovered);
  assert(sensor.update(40, limits, true, true) == Covered);
  assert(sensor.update(21, limits, true, true) == Covered);
  assert(sensor.update(21, limits, true, false) == Unknown);
  assert(sensor.update(21, limits, true, true) == Unknown);
  assert(sensor.update(40, limits, false, true) == Uncovered);
  assert(sensor.update(20, limits, false, true) == Covered);
  assert(sensor.update(41, {0, 0}, true, true) == Unknown);
}

static void checkPages() {
  Book book(BothButtons::Hold, 1000);
  for (uint32_t t = 20; t < 80; t += 20) {
    book.scan(t, 30, true);
    assert(book.position() == 0 && !book.tick(t, 0, true));
  }
  book.scan(80, 30, true);
  assert(book.position() == 2 && book.tick(80, 0, true));
  book.scan(100, 23, true);
  assert(book.position() == 0 && !book.tick(100, 0, true));
  book.scan(120, 30, true);
  book.scan(180, 30, true);
  assert(book.position() == 0);
  book.scan(200, 30, true);
  book.scan(220, 30, false);
  for (uint32_t t = 240; t <= 300; t += 20) book.scan(t, 30, true);
  assert(book.position() == 2 && book.tick(300, 0, true));
  book.scan(320, 16, true);
  assert(!book.tick(320, 0, true));
  book.scan(340, 16, true);
  book.scan(360, 16, true);
  book.scan(380, 16, true);
  assert(book.position() == 5 && 380 - 301 < 200);
  assert(!book.tick(381, 0, false) && book.position() == 0);

  Book rollover(BothButtons::Hold, 1000);
  for (uint32_t t = 0; t <= 60; t += 20) {
    rollover.scan(UINT32_MAX - 30 + t, 30, true);
  }
  assert(rollover.position() == 2);
}

static void checkLatch(BothButtons policy) {
  Book book(policy, 1000);
  for (uint32_t t = 0; t <= 60; t += 20) {
    book.tick(t, ButtonA, true);
    book.scan(t, 0, true);
  }
  assert(book.position() == 6 && !book.tick(61, ButtonA, true));
  assert(!book.tick(80, 0, true));
  assert(!book.tick(100, 0, true));
  assert(!book.tick(120, ButtonA, true));
  assert(book.tick(140, ButtonA, true));
  book.tick(160, ButtonA | ButtonB, true);
  assert(book.tick(180, ButtonA | ButtonB, true) == (policy == BothButtons::Hold));
  book.tick(200, ButtonB, true);
  assert(!book.tick(220, ButtonB, true));
  book.scan(240, 2, true);
  assert(!book.tick(240, ButtonA, true));
  for (uint32_t t = 260; t <= 320; t += 20) {
    book.tick(t, ButtonA, true);
    book.scan(t, 0, true);
  }
  assert(book.position() == 6 && !book.tick(321, ButtonA, true));
}

static void checkIdle() {
  Book book(BothButtons::Hold, 1000);
  for (uint32_t t = 0; t <= 60; t += 20) book.scan(t, 31, true);
  book.tick(80, ButtonA, true);
  assert(!book.tick(90, 0, true));  // bounce
  book.tick(100, ButtonA, true);
  assert(book.tick(120, ButtonA, true));
  assert(book.tick(1119, ButtonA, true));
  assert(!book.tick(1120, ButtonA, true));
  book.tick(1140, ButtonA | ButtonB, true);
  assert(book.tick(1160, ButtonA | ButtonB, true));
  assert(!book.tick(2160, ButtonA | ButtonB, true));
  for (uint32_t t = 2180; t <= 2240; t += 20) book.scan(t, 30, true);
  assert(!book.tick(2240, ButtonA | ButtonB, true));
  book.tick(2260, 0, true);
  assert(book.tick(2280, 0, true));
}

int main() {
  checkMasksAndGates();
  checkOptics();
  checkPages();
  checkLatch(BothButtons::Hold);
  checkLatch(BothButtons::Reset);
  checkIdle();
  std::puts("P2: masks, truth tables, optics, stabilization, latch and idle OK");
}
