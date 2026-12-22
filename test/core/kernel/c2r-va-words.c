/* K2's c2r, values VaList cannot read through `...` (queue 799, doc/core/SPEC.md §15.3's variadics): a struct, a union, a
   GNU vector, __int128 and unsigned __int128 passed to the program's own variadic function as their bytes in u64 words
   (c2r_rt::va_word), read back by va_arg word by word (c2r_rt::va_put): a 1-byte struct, a 12-byte one of an int and a
   double's halves, a 24-byte one, a union, a 16-byte vector, both 128-bit integers beside ints and doubles in one call, a
   struct argument with an effect among others in ci's order, a va_list passed on to the program's v-function that reads
   a struct, and 128-bit constants, large, small and negative, passed as such (799's review, H3: a constant's word bound
   with its type, never Rust's i32). Arbace's own, EPL-1.0.
   Item 423: every function translated and run as ci runs it, pinned (c2r-sample refused none of it silently):
   c2r-run: equal */
#include <stdarg.h>
#include <stdio.h>

struct tiny { char c; };
struct mid { int a; double d; };
struct big { long x, y, z; };
union u { int i; double d; char b[6]; };
typedef int v4 __attribute__((vector_size(16)));

static long long sum(const char *fmt, ...) {
  va_list ap;
  long long s = 0;
  va_start(ap, fmt);
  for (; *fmt; fmt++) {
    switch (*fmt) {
    case 't': { struct tiny t = va_arg(ap, struct tiny); s = s * 3 + t.c; break; }
    case 'm': { struct mid m = va_arg(ap, struct mid); s = s * 3 + m.a + (long long) (m.d * 8); break; }
    case 'b': { struct big b = va_arg(ap, struct big); s = s * 3 + b.x - b.y + b.z; break; }
    case 'u': { union u x = va_arg(ap, union u); s = s * 3 + x.b[0] + x.b[5]; break; }
    case 'v': { v4 v = va_arg(ap, v4); s = s * 3 + v[0] + v[1] * 2 + v[2] * 3 + v[3] * 4; break; }
    case 'I': { __int128 x = va_arg(ap, __int128); s = s * 3 + (long long) (x >> 64) + (long long) (x & 0xffff); break; }
    case 'U': { unsigned __int128 x = va_arg(ap, unsigned __int128); s = s * 3 + (long long) (x >> 100); break; }
    case 'i': s = s * 3 + va_arg(ap, int); break;
    case 'd': s = s * 3 + (long long) (va_arg(ap, double) * 4); break;
    }
  }
  va_end(ap);
  return s;
}

static int vbig(va_list ap) {
  struct big b = va_arg(ap, struct big);
  return (int) (b.x * 100 + b.y * 10 + b.z);
}

static int pass(int n, ...) {
  va_list ap;
  va_start(ap, n);
  int r = vbig(ap);
  va_end(ap);
  return r + n;
}

static int k;
static struct mid next(void) { struct mid m = { ++k, k * 0.5 }; return m; }

int main(void) {
  struct tiny t = { 'A' };
  struct mid m = { 7, 2.25 };
  struct big b = { 1000, 20, 3 };
  union u x;
  x.b[0] = 5; x.b[1] = 0; x.b[2] = 0; x.b[3] = 0; x.b[4] = 0; x.b[5] = 9;
  v4 v = { 1, 2, 3, 4 };
  __int128 i = ((__int128) 3 << 64) | 77;
  unsigned __int128 w = (unsigned __int128) 5 << 100;
  printf("t %lld\n", sum("t", t));
  printf("m %lld\n", sum("im", 4, m));
  printf("b %lld\n", sum("bi", b, 6));
  printf("u %lld\n", sum("u", x));
  printf("v %lld\n", sum("v", v));
  printf("I %lld\n", sum("iIdU", 2, i, 1.5, w));
  printf("mix %lld\n", sum("tmbuvIU", t, m, b, x, v, i, w));
  k = 0;
  printf("order %lld %d\n", sum("mim", next(), k, next()), k);
  printf("pass %d\n", pass(1, b));
  printf("lit %lld\n", sum("IiIIU", (__int128) 7 << 64, 5, (__int128) 9, (__int128) -3, (unsigned __int128) 1 << 120));
  return 0;
}
