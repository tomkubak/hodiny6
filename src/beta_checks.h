#pragma once
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
#include <math.h>

inline bool parseSetting(const char* raw, long lo, long hi, long& result) {
  char* end;
  errno = 0;
  long value = strtol(raw, &end, 10);
  if (errno || end == raw || *end || value < lo || value > hi) return false;
  result = value;
  return true;
}

inline bool rtcEdgeReady(uint32_t requested, uint32_t now, long usec) {
  return now > requested && usec < 20000;
}

// Nejjemnější rozlišení PWM, které LEDC z krystalu 40 MHz při dané frekvenci zvládne.
// Nejvýš 13 bitů: v plných 14 čip neumí 100% střídu (přeteče čítač).
inline uint8_t pwmBitsFor(uint32_t hz) {
  uint8_t bits = 13;
  while (bits > 8 && ((uint64_t)hz << bits) > 40000000ULL) bits--;
  return bits;
}

inline int pwmTop(uint8_t bits) { return (1 << bits) - 1; }

// Kolik kroků PWM z periody digitrony svítí. maxPct je strop jasu (ochrana digitronů) –
// nejkratší pulz minOnUs ho nikdy nepřekročí.
inline int brightTicks(int pct, int maxPct, uint32_t minOnUs, uint32_t hz, uint8_t bits) {
  if (pct <= 0) return 0;
  if (pct > 100) pct = 100;
  const int top = pwmTop(bits), cap = (int)lroundf(maxPct / 100.0f * top);
  int on = (int)lroundf(pct / 100.0f * maxPct / 100.0f * top);
  const uint64_t least = ((uint64_t)minOnUs * hz * (1ULL << bits) + 500000ULL) / 1000000ULL;
  if ((uint64_t)on < least) on = least < (uint64_t)cap ? (int)least : cap;
  return on < 1 ? 1 : on;
}
