#include "p2_config.codex.h"

constexpr uint8_t ReceiverPins[p2::ChannelCount] = {A0, A1, A2, A3, A4};
constexpr uint8_t EmitterPins[p2::ChannelCount] = {4, 5, 6, 7, 8};
constexpr uint8_t ButtonAPin = 2;
constexpr uint8_t ButtonBPin = 3;
constexpr uint8_t LedPin = 9;
constexpr uint8_t LatchModePin = 10;
constexpr uint8_t CoverPin = 11;
constexpr uint16_t SettleUs = 200;

struct Sample {
  uint16_t off1;
  uint16_t on;
  uint16_t off2;
  int16_t delta;
};

p2::Book *book;
p2::Channel channels[p2::ChannelCount];
uint32_t lastScan;

Sample measure(uint8_t channel) {
  const uint8_t receiver = ReceiverPins[channel];
  const uint8_t emitter = EmitterPins[channel];
  analogRead(receiver);  // Settle the ADC multiplexer before sampling OFF.
  const uint16_t off1 = analogRead(receiver);
  digitalWrite(emitter, HIGH);
  delayMicroseconds(SettleUs);
  const uint16_t on = analogRead(receiver);
  digitalWrite(emitter, LOW);
  delayMicroseconds(SettleUs);
  const uint16_t off2 = analogRead(receiver);
  return {off1, on, off2, p2::difference(off1, on, off2)};
}

bool coverOpen() {
  return !config::UseCoverSwitch || digitalRead(CoverPin) == LOW;
}

uint8_t readButtons() {
  return (digitalRead(ButtonAPin) == LOW ? p2::ButtonA : 0) |
         (digitalRead(ButtonBPin) == LOW ? p2::ButtonB : 0);
}

void printSample(uint32_t now, const Sample *samples, uint8_t usable, uint8_t known,
                 uint8_t covered, bool led) {
  Serial.print(now);
  for (uint8_t i = 0; i < p2::ChannelCount; ++i) {
    Serial.print(','); Serial.print(samples[i].off1);
    Serial.print(','); Serial.print(samples[i].on);
    Serial.print(','); Serial.print(samples[i].off2);
    Serial.print(','); Serial.print(samples[i].delta);
  }
  Serial.print(','); Serial.print(usable);
  Serial.print(','); Serial.print(known);
  Serial.print(','); Serial.print(covered);
  Serial.print(','); Serial.print(book->position());
  Serial.print(','); Serial.println(led);
}

void setup() {
  for (uint8_t i = 0; i < p2::ChannelCount; ++i) {
    digitalWrite(EmitterPins[i], LOW);
    pinMode(EmitterPins[i], OUTPUT);
  }
  digitalWrite(LedPin, LOW);
  pinMode(LedPin, OUTPUT);
  pinMode(ButtonAPin, INPUT_PULLUP);
  pinMode(ButtonBPin, INPUT_PULLUP);
  pinMode(LatchModePin, INPUT_PULLUP);
  if (config::UseCoverSwitch) pinMode(CoverPin, INPUT_PULLUP);
  const auto bothButtons = digitalRead(LatchModePin) == LOW ? p2::BothButtons::Reset
                                                          : p2::BothButtons::Hold;
  static p2::Book state(bothButtons, config::IdleMs);
  book = &state;
  if (config::PrintDiagnostics) {
    Serial.begin(115200);
    Serial.println(F("t_ms,off1_1,on_1,off2_1,d1,off1_2,on_2,off2_2,d2,off1_3,on_3,off2_3,d3,"
                     "off1_4,on_4,off2_4,d4,off1_5,on_5,off2_5,d5,usable,known,covered,position,led"));
  }
}

void loop() {
  const uint32_t now = millis();
  const bool open = coverOpen();
  digitalWrite(LedPin, book->tick(now, readButtons(), open) ? HIGH : LOW);
  if (!open) {
    for (auto &channel : channels) channel.reset();
    return;
  }
  if (now - lastScan < p2::ScanMs) return;
  lastScan = now;
  Sample samples[p2::ChannelCount];
  uint8_t usable = 0;
  uint8_t known = 0;
  uint8_t covered = 0;
  for (uint8_t i = 0; i < p2::ChannelCount; ++i) {
    samples[i] = measure(i);
    const Sample &sample = samples[i];
    const uint8_t bit = 1u << i;
    const bool ok = p2::sampleUsable(sample.off1, sample.on, sample.off2,
                                     config::AmbientDriftLimit[i]);
    if (ok) usable |= bit;
    const auto value = channels[i].update(sample.delta, config::Thresholds[i],
                                           config::CoverIncreasesDelta, ok);
    if (value != p2::Unknown) known |= bit;
    if (value == p2::Covered) covered |= bit;
  }
  const bool stillOpen = coverOpen();
  if (stillOpen) book->scan(now, covered, known == (1u << p2::ChannelCount) - 1);
  const bool led = book->tick(millis(), readButtons(), stillOpen);
  digitalWrite(LedPin, led ? HIGH : LOW);
  if (config::PrintDiagnostics) printSample(now, samples, usable, known, covered, led);
}
