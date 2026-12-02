#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdlib>

using std::max;
using std::min;
using byte = uint8_t;

constexpr int INPUT = 0, OUTPUT = 1, INPUT_PULLUP = 2, LOW = 0, HIGH = 1;
using portMUX_TYPE = int;
constexpr int portMUX_INITIALIZER_UNLOCKED = 0;
inline void portENTER_CRITICAL(portMUX_TYPE*) {}
inline void portEXIT_CRITICAL(portMUX_TYPE*) {}

struct SerialStub {
  void begin(int) {}
  void println(const char*) {}
  template <typename... Args> void printf(const char*, Args...) {}
};
inline SerialStub Serial;

void pinMode(int, int);
void digitalWrite(int, int);
int digitalRead(int);
int analogRead(int);
void delay(unsigned long);
unsigned long millis();

template <typename T, typename L, typename H>
T constrain(T valor, L minimo, H maximo) {
  return std::clamp(valor, static_cast<T>(minimo), static_cast<T>(maximo));
}

inline long map(long x, long deMin, long deMax, long paraMin, long paraMax) {
  return (x - deMin) * (paraMax - paraMin) / (deMax - deMin) + paraMin;
}
