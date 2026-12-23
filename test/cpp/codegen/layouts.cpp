// The layouts and alignments declarations give (fault-classes-1223): alignas and GNU's aligned on members, variables and typedefs
// ([dcl.align]), an enumeration's underlying type by its enumerators ([dcl.enum]/7) and their types before the closing brace (/5); all
// but the class's own alignment had been dropped, without a word. (packed members are refused by name.)
#include <cstdio>
#include <cstdint>
#include <cstddef>
enum E1 { a = 0x100000000, b = a + 1 };
enum E2 { c = 0xffffffffu, d = 3 };
enum E3 { f = -1, g = 0x80000000 };
enum __attribute__((packed)) E5 { h = 200 };
struct A { char c; alignas(16) char d; };
struct B { char c; [[gnu::aligned(32)]] int i; char e; };
typedef int I __attribute__((aligned(16)));
typedef I J;
struct C { char c; J j; };
struct D { char c; A a; };
struct [[gnu::aligned(8)]] F { char c; };
template <class T> struct Buf { char tag; alignas(T) unsigned char raw[sizeof(T)]; };
alignas(64) char global_buf[3];
alignas(32) static int internal_int = 7;
static E1 e1 = b;
bool at(const void* p, unsigned long n) { return reinterpret_cast<std::uintptr_t>(p) % n == 0; }
bool local() {
  alignas(64) char x[3];
  int y __attribute__((aligned(32))) = 1;
  alignas(128) static char z[5];
  J k = 2;
  return at(x, 64) && at(&y, 32) && at(z, 128) && at(&k, 16);
}
int main() {
  printf("%zu %zu %zu %zu\n", sizeof(E1), sizeof(E2), sizeof(E3), sizeof(E5));
  printf("%lu %u %lld %d %d\n", (unsigned long)e1, (unsigned)c, (long long)g, c > -1, h);
  printf("%zu %zu %zu %zu %zu %zu\n", sizeof(A), sizeof(B), sizeof(C), sizeof(D), sizeof(F), sizeof(Buf<double>));
  printf("%zu %zu %zu %zu\n", alignof(A), alignof(B), alignof(I), alignof(global_buf));
  printf("%zu %zu %zu\n", offsetof(B, e), offsetof(C, j), offsetof(D, a));
  A x{1, 2}, y = x;
  B z{1, 2, 3};
  Buf<double> w{};
  printf("%d %d %d\n", y.d, z.i, z.e);
  printf("%d %d %d %d %d %d\n", at(global_buf, 64), at(&internal_int, 32), at(&x.d, 16), at(&z.i, 32), at(w.raw, 8), local());
}
