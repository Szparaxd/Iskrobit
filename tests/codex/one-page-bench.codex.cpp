#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using std::int8_t;
using std::uint8_t;
using std::uint16_t;
using std::uint32_t;

constexpr int LOW = 0;
constexpr int HIGH = 1;
constexpr int OUTPUT = 1;
constexpr int INPUT_PULLUP = 2;
constexpr int A0 = 14;

#define F(value) value

void expect(bool condition, const char* message) {
    if (!condition) {
        std::cerr << message << '\n';
        std::exit(1);
    }
}

struct SerialPort {
    std::ostringstream stream;

    void begin(unsigned long rate) {
        expect(rate == 115200, "Unexpected logger baud rate");
    }

    template <typename T>
    void print(T value) {
        stream << value;
    }

    void print(uint8_t value) {
        stream << static_cast<int>(value);
    }

    void print(int8_t value) {
        stream << static_cast<int>(value);
    }

    template <typename T>
    void println(T value) {
        print(value);
        stream << '\n';
    }
};

SerialPort Serial;
std::array<int, 20> pins;
std::array<int, 20> modes;
std::vector<int> captureOrder;
uint32_t emulatedMs;
uint32_t emulatedUs;
int detectorOffReading;
int detectorOnReading;
int detectorTrailingReading;

void pinMode(int pin, int mode) { modes.at(pin) = mode; }
void digitalWrite(int pin, int level) { pins.at(pin) = level; }
int digitalRead(int pin) { return pins.at(pin); }
uint32_t millis() { return emulatedMs; }
uint32_t micros() { return emulatedUs; }
void delayMicroseconds(unsigned int duration) { emulatedUs += duration; }

int analogRead(int pin) {
    expect(pin == A0, "Optical logger read the wrong input");
    const int emitterLevel = pins.at(6);
    captureOrder.push_back(emitterLevel);
    emulatedUs += 100;
    if (emitterLevel == HIGH) {
        return detectorOnReading;
    }
    return captureOrder.size() % 3 == 0 ? detectorTrailingReading : detectorOffReading;
}

#include "../../firmware/codex/page_sensor_test/page_sensor_test.ino"

void startBench(uint32_t time, bool barrier) {
    Serial.stream.str("");
    Serial.stream.clear();
    pins.fill(HIGH);
    modes.fill(0);
    pins.at(4) = LOW;
    pins.at(7) = barrier ? LOW : HIGH;
    emulatedMs = time;
    emulatedUs = 0;
    detectorOffReading = 950;
    detectorOnReading = 700;
    detectorTrailingReading = 950;
    captureOrder.clear();
    setup();
    expect(modes.at(6) == OUTPUT && pins.at(6) == LOW, "Emitter must boot off");
    expect(modes.at(2) == INPUT_PULLUP && modes.at(4) == INPUT_PULLUP,
           "Both M4 contacts need a defined open level");
}

void sampleAt(uint32_t time) {
    emulatedMs = time;
    loop();
    expect(pins.at(6) == LOW, "Emitter remained on after the optical sample");
}

std::vector<std::string> rows() {
    std::istringstream input(Serial.stream.str());
    std::vector<std::string> result;
    for (std::string line; std::getline(input, line);) {
        result.push_back(line);
    }
    return result;
}

int main() {
    startBench(0, false);
    sampleAt(0);
    sampleAt(15);
    expect(rows().size() == 2, "Logger emitted a sample before its next period");
    expect(rows().at(0) == "seq,t_ms,method,adc_off,adc_on,delta,adc_ok,pulse_us,m4_raw,m4_state,ref_raw,skipped,adc_off2",
           "CSV header does not match the capture contract");
    expect(rows().at(1) == "0,0,T-IR,950,700,250,1,300,2,-1,0,0,950",
           "First optical sample or M4 startup is wrong");
    expect(captureOrder == std::vector<int>{LOW, HIGH, LOW}, "Optical captures must run OFF, ON, OFF");

    sampleAt(20);
    pins.at(3) = LOW;
    sampleAt(40);
    sampleAt(60);
    expect(rows().back() == "3,60,T-IR,950,700,250,1,300,2,0,1,0,950",
           "Released M4 must stabilize and the external marker must remain independent");
    pins.at(4) = HIGH;
    sampleAt(80);
    expect(rows().back() == "4,80,T-IR,950,700,250,1,300,0,-1,1,0,950",
           "Open NO and NC must invalidate the stable state immediately");
    pins.at(2) = LOW;
    pins.at(4) = LOW;
    sampleAt(100);
    expect(rows().back() == "5,100,T-IR,950,700,250,1,300,3,-1,1,0,950",
           "Closed NO and NC must invalidate the stable state");
    sampleAt(120);
    sampleAt(140);
    sampleAt(160);
    expect(rows().back() == "8,160,T-IR,950,700,250,1,300,3,-1,1,0,950",
           "Both contacts closed must remain invalid after the stability window");
    pins.at(4) = HIGH;
    sampleAt(180);
    sampleAt(200);
    sampleAt(220);
    expect(rows().back() == "11,220,T-IR,950,700,250,1,300,1,-1,1,0,950",
           "Pressed M4 must not become stable early");
    sampleAt(240);
    expect(rows().back() == "12,240,T-IR,950,700,250,1,300,1,1,1,0,950",
           "Pressed M4 did not become stable");
    sampleAt(300);
    expect(rows().back() == "15,300,T-IR,950,700,250,1,300,1,-1,1,2,950",
           "A late capture must report skipped slots and restart M4 confirmation");

    startBench(4294967286u, true);
    detectorOffReading = 1023;
    detectorOnReading = 1021;
    detectorTrailingReading = 1023;
    sampleAt(4294967286u);
    expect(rows().back() == "0,4294967286,O5,1023,1021,2,1,300,2,-1,0,0,1023",
           "An upper-rail reading in darkness must remain usable");
    sampleAt(9);
    expect(rows().size() == 2, "An early sample leaked across the millis rollover");
    detectorOffReading = 4;
    detectorOnReading = 7;
    detectorTrailingReading = 6;
    sampleAt(10);
    expect(rows().back() == "1,10,O5,4,7,-2,0,300,2,-1,0,0,6",
           "Logger must preserve negative delta and flag the clipped signal after rollover");
    detectorOffReading = 900;
    detectorOnReading = 550;
    detectorTrailingReading = 960;
    sampleAt(30);
    expect(rows().back() == "2,30,O5,900,550,380,1,300,2,-1,0,0,960",
           "Optical delta must use the average of both ambient readings");
    detectorOffReading = 1000;
    detectorOnReading = 300;
    detectorTrailingReading = 3;
    sampleAt(50);
    expect(rows().back() == "3,50,O5,1000,300,202,0,300,2,0,0,0,3",
           "Clipping at the trailing ambient sample must mark the record invalid");
    std::cout << "OK: optical CSV, M4, reference, skipped captures and timer rollover\n";
}
