#ifndef PAGE_SENSOR_SETTLE_US
#define PAGE_SENSOR_SETTLE_US 200
#endif

constexpr uint8_t emitterPin = 6;
constexpr uint8_t opticalPin = A0;
constexpr uint8_t m4NoPin = 2;
constexpr uint8_t m4NcPin = 4;
constexpr uint8_t referencePin = 3;
constexpr uint8_t barrierSelectPin = 7;
constexpr uint16_t samplePeriodMs = 20;
constexpr uint16_t m4StableMs = 50;
constexpr unsigned int opticalSettleUs = PAGE_SENSOR_SETTLE_US;
constexpr int adcFloor = 8;

bool barrierSelected;
uint32_t nextSampleMs;
uint32_t sequence;
int8_t m4Candidate;
uint32_t m4CandidateSinceMs;

int8_t readStableM4(uint8_t raw, uint32_t nowMs, bool missedSample) {
    int8_t observed = -1;
    if (raw == 1) {
        observed = 1;
    } else if (raw == 2) {
        observed = 0;
    }

    if (observed != m4Candidate || missedSample) {
        m4Candidate = observed;
        m4CandidateSinceMs = nowMs;
    }

    if (nowMs - m4CandidateSinceMs < m4StableMs) {
        return -1;
    }
    return m4Candidate;
}

void setup() {
    digitalWrite(emitterPin, LOW);
    pinMode(emitterPin, OUTPUT);
    pinMode(m4NoPin, INPUT_PULLUP);
    pinMode(m4NcPin, INPUT_PULLUP);
    pinMode(referencePin, INPUT_PULLUP);
    pinMode(barrierSelectPin, INPUT_PULLUP);
    barrierSelected = digitalRead(barrierSelectPin) == LOW;

    Serial.begin(115200);
    Serial.println(F("seq,t_ms,method,adc_off,adc_on,delta,adc_ok,pulse_us,m4_raw,m4_state,ref_raw,skipped,adc_off2"));
    nextSampleMs = millis();
    sequence = 0;
    m4Candidate = -1;
    m4CandidateSinceMs = nextSampleMs;
}

void loop() {
    const uint32_t nowMs = millis();
    const uint32_t latenessMs = nowMs - nextSampleMs;
    // The upper half of the unsigned range means the deadline is still ahead.
    if (latenessMs >= 0x80000000UL) {
        return;
    }
    const uint32_t skipped = latenessMs / samplePeriodMs;
    nextSampleMs += (skipped + 1) * samplePeriodMs;
    sequence += skipped;

    const bool noClosed = digitalRead(m4NoPin) == LOW;
    const bool ncClosed = digitalRead(m4NcPin) == LOW;
    const uint8_t m4Raw = static_cast<uint8_t>(noClosed) | (static_cast<uint8_t>(ncClosed) << 1);
    const int8_t m4State = readStableM4(m4Raw, nowMs, skipped != 0);
    const int referenceRaw = digitalRead(referencePin) == LOW;

    const int adcOff = analogRead(opticalPin);
    digitalWrite(emitterPin, HIGH);
    const uint32_t pulseStartUs = micros();
    delayMicroseconds(opticalSettleUs);
    const int adcOn = analogRead(opticalPin);
    digitalWrite(emitterPin, LOW);
    const uint32_t pulseUs = micros() - pulseStartUs;
    delayMicroseconds(opticalSettleUs);
    const int adcOff2 = analogRead(opticalPin);
    // Sample the ambient light on either side of the illuminated reading.
    const int ambient = (adcOff + adcOff2 + 1) / 2;
    const int adcOk = adcOff > adcFloor && adcOn > adcFloor && adcOff2 > adcFloor;

    Serial.print(sequence++);
    Serial.print(',');
    Serial.print(nowMs);
    Serial.print(',');
    Serial.print(barrierSelected ? F("O5") : F("T-IR"));
    Serial.print(',');
    Serial.print(adcOff);
    Serial.print(',');
    Serial.print(adcOn);
    Serial.print(',');
    Serial.print(ambient - adcOn);
    Serial.print(',');
    Serial.print(adcOk);
    Serial.print(',');
    Serial.print(pulseUs);
    Serial.print(',');
    Serial.print(m4Raw);
    Serial.print(',');
    Serial.print(m4State);
    Serial.print(',');
    Serial.print(referenceRaw);
    Serial.print(',');
    Serial.print(skipped);
    Serial.print(',');
    Serial.println(adcOff2);
}
