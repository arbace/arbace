/* c2r-run: equal
   A floating constant converted to an integer type (SPEC, "A floating constant's range"): where the type holds the number cut
   toward zero, that number, whatever its size (an unsigned long's upper half, 128 bits); where it doesn't, C defines nothing
   and gcc has two answers of its own at every level: the nearest end of the type in a static object's initializer, the
   machine's conversion in a function. Our own writing. */
#include <stdio.h>
typedef unsigned __int128 wide;
static const unsigned long top = 1.5e19, steps[] = {0x1p63, 0x1.8p63, 9223372036854774784.0, 0.99, 0x1.fffffep63f};
static const long floor_ = -0x1p63, most = 0x1.fffffffffffffp62;
static const wide far_ = 0x1.8p100;
static const __int128 deep = -0x1p120;
static const unsigned char dim = -3.0, full = 300.5, part = 255.9;
static const signed char low = -200.0, high = 128.0;
static const unsigned short many = 70000.0;
static const int past = 3e9, under = -3e9f;
static const unsigned none = -1.0, over = 0x1p40;
static const unsigned long less = -5.0;
static const _Bool some = 0.25, no = -0.0;
struct knob { unsigned level : 5; signed bias : 6; unsigned long reach : 40; _Bool on : 1; };
static const struct knob k0 = {30.9, -31.5, 0x1.8p39, 0.4};
#define TWO(v) (unsigned long)((wide)(v) >> 64), (unsigned long)(v)

int main(void) {
  printf("%lu %lu %lu %lu %lu %lu\n", top, steps[0], steps[1], steps[2], steps[3], steps[4]);
  printf("%ld %ld %lx.%lx %lx.%lx\n", floor_, most, TWO(far_), TWO(deep));
  printf("%d %d %d %d %d %d\n", dim, full, part, low, high, many);
  printf("%d %d %u %u %lu\n", past, under, none, over, less);
  printf("%d %d %d %d %ld %d\n", some, no, k0.level, k0.bias, (long)k0.reach, k0.on);
  unsigned long a = 1.5e19, b = (unsigned long)0x1.8p63f;
  wide c = 0x1.8p127;
  a += b == steps[1];
  printf("%lu %lu %lx.%lx %d\n", a, b, TWO(c), a > 1.4e19);
  static const unsigned long inner = 0x1.4p63;
  static const unsigned char bright = 260.0, row[] = {300.5f, -1.0, 7.9, (unsigned char)-0.5};
  static struct knob kept[2] = {{33.0, -40.0f, 1.5, 9.0}};
  struct knob k = {.level = 17.99, .bias = -0.5, .reach = 1e12, .on = 1e-30};
  printf("%lu %d %d %d %ld %d\n", inner, bright, k.level, k.bias, (long)k.reach, k.on);
  printf("%d %d %d %d %d %d %d %d\n", row[0], row[1], row[2], row[3], kept[0].level, kept[0].bias, (int)kept[0].reach, kept[0].on);
  int i = 3e9; unsigned u = -1.0; unsigned char n = 300.5;
  printf("%d %u %d\n", i, u, n);
  return 0;
}
