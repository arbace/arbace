// cpp-ordinary-cures-1225: __builtin_bit_cast in constants and at run time, of scalars, classes, an array and a pointer's round trip
extern "C" int printf(const char *, ...);
struct F { float f; }; struct P2 { short a; short b; }; struct Pad { char c; int i; }; struct Raw { unsigned char b[8]; };
constexpr unsigned cu = __builtin_bit_cast(unsigned, 1.0f);
static_assert(cu == 0x3f800000u);
constexpr double cd = __builtin_bit_cast(double, 0x4000000000000000ull);
constexpr P2 cp = __builtin_bit_cast(P2, 0x00030002u);
int main(int argc, char **) {
  float f = 1.0f + (argc - 1); unsigned u = __builtin_bit_cast(unsigned, f); F g = __builtin_bit_cast(F, u + 0x00800000u);
  unsigned char arr[4] = {0, 0, 0x80, 0x3f}; float h = __builtin_bit_cast(float, arr);
  int x = 5; int *p = &x; unsigned long pv = __builtin_bit_cast(unsigned long, p); int *q = __builtin_bit_cast(int *, pv);
  P2 pr = __builtin_bit_cast(P2, u); Pad pd{'a', 7}; Raw raw = __builtin_bit_cast(Raw, pd);
  printf("%u %g %d %d %u %g %g %d %d %d %d %d\n", cu, cd, cp.a, cp.b, u, (double)g.f, (double)h, *q, pr.a, pr.b, raw.b[0], raw.b[4]);
}
