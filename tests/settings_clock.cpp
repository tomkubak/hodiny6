#include "../src/beta_checks.h"
#include <cassert>
#include <initializer_list>

int main() {
  long value = 42;
  assert(!parseSetting("", 0, 100, value));
  assert(!parseSetting("abc", 0, 100, value));
  assert(!parseSetting("80%", 0, 100, value));
  assert(!parseSetting("101", 0, 100, value));
  assert(!parseSetting("-1", 0, 100, value));
  assert(!parseSetting("99999999999999999999999", 0, 100, value));
  assert(value == 42);
  assert(parseSetting("-1", -1, 63, value) && value == -1);
  assert(parseSetting("100", 0, 100, value) && value == 100);
  assert(!rtcEdgeReady(45, 45, 850000));
  assert(!rtcEdgeReady(45, 45, 100));
  assert(!rtcEdgeReady(45, 44, 100));
  assert(rtcEdgeReady(45, 46, 1200));
  assert(!rtcEdgeReady(45, 46, 20000));
  assert(rtcEdgeReady(45, 47, 2000));

  // rozlišení PWM: nejvýš 13 bitů a vždy se vejde do 40 MHz
  assert(pwmBitsFor(30) == 13 && pwmBitsFor(300) == 13 && pwmBitsFor(1000) == 13);
  assert(pwmBitsFor(5000) == 12 && pwmBitsFor(20000) == 10);
  for (uint32_t hz = 30; hz <= 20000; hz++) {
    const uint8_t b = pwmBitsFor(hz);
    assert(((uint64_t)hz << b) <= 40000000ULL);            // dělička >= 1
    assert(40000000.0 / ((double)hz * (1 << b)) < 1024);   // dělička má 10 bitů
  }

  // jas: 0 % nesvítí, nenulový svítí vždy, strop se nepřekročí ani kvůli nejkratšímu pulzu
  assert(brightTicks(0, 100, 500, 300, 13) == 0);
  assert(brightTicks(100, 100, 0, 300, 13) == pwmTop(13));
  assert(brightTicks(20, 10, 0, 300, 13) == 164);          // 2 % z 8191
  assert(brightTicks(1, 1, 0, 20000, 10) == 1);
  assert(brightTicks(1, 100, 100, 1000, 13) == 819);       // 100 us z 1 ms
  for (uint32_t hz : {30u, 300u, 1000u, 5000u, 20000u})
    for (int cap = 1; cap <= 100; cap++)
      for (int pct = 1; pct <= 100; pct++)
        for (uint32_t mn : {0u, 20u, 1000u}) {
          const uint8_t b = pwmBitsFor(hz);
          const int t = brightTicks(pct, cap, mn, hz, b);
          assert(t >= 1 && t <= (int)lroundf(cap / 100.0f * pwmTop(b)) && t <= pwmTop(b));
        }
}
