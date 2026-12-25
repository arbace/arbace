/* c-va-align-1224: the places of the arguments past the last named one (x86-64's psABI 3.5.7): each in slots of 8 bytes, one
   aligned at 16 bytes or more at the next multiple of its alignment, the area's start at a multiple of the greatest. Each type
   after 1, 2, 7 and 8 ints, read by va_arg, by a copied va_list, and passed on by __builtin_va_arg_pack. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef __int128 i128;
struct ld { long double x; };
struct a16 { _Alignas(16) long a; long b; };
struct a32 { _Alignas(32) long a; char c[40]; };
struct a64 { _Alignas(64) int a; };
struct i1 { i128 x; };
struct p24 { long a, b, c; };
struct pk { char c; i128 x; } __attribute__((packed));
typedef int int16a __attribute__((aligned(16)));
typedef struct p24 p24a __attribute__((aligned(32)));
typedef _Complex long double cld;
typedef long v2 __attribute__((vector_size(16)));

static int bad;
static void mis(const char *what, const void *p, unsigned long al) {
  if ((unsigned long)p % al) { bad++; printf("%s misaligned\n", what); }
}

/* f: a word a letter, i an int */
static void show(const char *f, va_list ap) {
  for (; *f; f++) switch (*f) {
    case 'i': printf(" %d", va_arg(ap, int)); break;
    case 'd': printf(" %g", va_arg(ap, double)); break;
    case 'L': printf(" %Lg", va_arg(ap, long double)); break;
    case 'q': { i128 q = va_arg(ap, i128); printf(" %lx:%lx", (long)(q >> 64), (long)q); break; }
    case 'l': { struct ld s = va_arg(ap, struct ld); printf(" {%Lg}", s.x); break; }
    case 'a': { struct a16 s = va_arg(ap, struct a16); mis("a16", &s, 16); printf(" {%ld %ld}", s.a, s.b); break; }
    case 'b': { struct a32 s = va_arg(ap, struct a32); mis("a32", &s, 32); printf(" {%ld %s}", s.a, s.c); break; }
    case 'c': { struct a64 s = va_arg(ap, struct a64); mis("a64", &s, 64); printf(" {%d}", s.a); break; }
    case 'I': { struct i1 s = va_arg(ap, struct i1); printf(" {%ld}", (long)s.x); break; }
    case 's': { struct p24 s = va_arg(ap, struct p24); printf(" {%ld %ld %ld}", s.a, s.b, s.c); break; }
    case 'S': { p24a s = va_arg(ap, p24a); printf(" {%ld %ld %ld}", s.a, s.b, s.c); break; }
    case 'k': { struct pk s = va_arg(ap, struct pk); printf(" {%d %ld}", s.c, (long)s.x); break; }
    case 'j': printf(" %d", va_arg(ap, int16a)); break;
    case 'C': { cld z = va_arg(ap, cld); printf(" %Lg+%Lgi", __real__ z, __imag__ z); break; }
    case 'v': { v2 w = va_arg(ap, v2); printf(" <%ld %ld>", w[0], w[1]); break; }
    case 'B': { _BitInt(200) w = va_arg(ap, _BitInt(200)); printf(" %ld", (long)(w >> 100)); break; }
  }
}
static __attribute__((noinline)) void pr(const char *f, ...) {
  va_list ap, aq;
  va_start(ap, f); va_copy(aq, ap);
  printf("%s:", f); show(f, ap); va_end(ap);
  printf(" |"); show(f, aq); va_end(aq);
  puts("");
}
/* passed on: after nothing, and after an int of its own */
extern inline __attribute__((always_inline, gnu_inline)) void fwd(const char *f, ...) { pr(f, __builtin_va_arg_pack()); }
extern inline __attribute__((always_inline, gnu_inline)) void fwd1(const char *f, ...) { pr(f, 70, __builtin_va_arg_pack()); }

#define AT(T, v) \
  do { \
    pr("i" #T "i", 1, v, 9); \
    pr("ii" #T "i", 1, 2, v, 9); \
    pr("iiiiiii" #T "i", 1, 2, 3, 4, 5, 6, 7, v, 9); \
    pr("iiiiiiii" #T #T "i", 1, 2, 3, 4, 5, 6, 7, 8, v, v, 9); \
    pr("d" #T "di", 1.5, v, 2.5, 9); \
    fwd("i" #T "i", 1, v, 9); \
    fwd1("i" #T "i", v, 9); \
    fwd1("ii" #T "i" #T, 1, v, 9, v); \
  } while (0)

int main(void) {
  struct ld l = {1.25L};
  struct a16 a = {16, 17};
  struct a32 b = {32, "thirty-two"};
  struct a64 c = {64};
  struct i1 I = {-3};
  struct p24 s = {241, 242, 243};
  p24a S = {251, 252, 253};
  struct pk k = {5, 6};
  int16a j = 160;
  cld z = 1.5L + 2.5Li;
  v2 v = {21, 22};
  _BitInt(200) B = (_BitInt(200))77 << 100;
  AT(L, 3.5L);
  AT(q, ((i128)0x1234 << 64 | 0x5678));
  AT(l, l);
  AT(a, a);
  AT(b, b);
  AT(c, c);
  AT(I, I);
  AT(s, s);
  AT(S, S);
  AT(k, k);
  AT(j, j);
  AT(C, z);
  AT(v, v);
  AT(B, B);
  pr("abLqcs", a, b, 2.0L, (i128)7, c, s);
  pr("LiLiqi", 1.0L, 1, 2.0L, 2, (i128)3, 3);
  /* the library's own reader */
  char buf[200];
  printf("%d %Lg %d %Lg|\n", 1, 2.5L, 3, 4.5L);
  snprintf(buf, sizeof buf, "%d %d %d %d %d %d %d %Lg %s", 1, 2, 3, 4, 5, 6, 7, 8.5L, "end");
  puts(buf);
  int n = 0; long double x = 0, y = 0;
  sscanf("5 6.5 7.5", "%d %Lf %Lf", &n, &x, &y);
  printf("%d %Lg %Lg bad %d\n", n, x, y, bad);
  return 0;
}
