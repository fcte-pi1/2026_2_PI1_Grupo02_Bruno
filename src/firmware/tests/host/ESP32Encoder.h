#pragma once
#include <cstdint>

enum class puType { up };

struct ESP32Encoder {
  static inline puType useInternalWeakPullResistors;
  int64_t pulsos = 0;

  void attachHalfQuad(int, int) {}
  int64_t getCount() const { return pulsos; }
};
