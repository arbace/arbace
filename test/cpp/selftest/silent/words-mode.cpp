// cpp-words-2-1224 (the dropped words' mod3 and modb): GNU's mode(M) gives a variable, member, parameter, enumeration, bit-field or
// typedef its integer type of M's width, the signedness kept (g++ 15.2's and clang++ 23's values); aligned(8) on a variable, a kept
// word, the control
extern "C" int printf(const char *, ...); typedef unsigned long ul;
typedef int DI __attribute__((mode(DI))); int q __attribute__((mode(QI))) = 300; unsigned __attribute__((mode(HI))) h = 70000; typedef double DF; [[gnu::mode(TI)]] int t; struct S { int a __attribute__((mode(HI))); char c; }; enum __attribute__((mode(QI))) E { a, b }; int f(int p __attribute__((mode(DI)))) { return sizeof p; } typedef unsigned W __attribute__((mode(word)));
int f2(int) { return 1; } int f2(long) { return 2; } int f2(signed char) { return 3; } int f2(short) { return 4; } struct T { int a : 4 __attribute__((mode(DI))); };
int al __attribute__((aligned(8)));
int main() { int l __attribute__((mode(DI))) = 1L << 40; static int z __attribute__((mode(QI))); printf("%lu %d %u %lu %lu %lu %lu %d %lu %ld %lu\n", sizeof(DI), q, h, sizeof(DF), sizeof(t), sizeof(S), sizeof(E), f(1), sizeof(W), (long)l, sizeof z);
  int x __attribute__((mode(DI))) = 1; int y __attribute__((mode(__QI__))) = 1; [[gnu::mode(HI)]] int w = 1; auto g = [](int p __attribute__((mode(DI)))) { return f2(p); }; printf("%d %d %d %d %lu\n", f2(x), f2(y), f2(w), g(1), (ul)&al % 8); }
