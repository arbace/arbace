/* K3-S6's harder shims, item 350 (doc/core/SPEC.md §15.18 item 14, 865-D9; item 340's finding): file-scope objects and
   functions that a function the C shim holds whole names only inside a type, the kernel's percpu `typeof(var)` when no
   asm operand names var too. A type is a declaration's data, no place.ref, so at 02d8cd7e4 held-refs missed every one:
   the shim printed held_types and held_param as written, naming gt, gs, gc, ga, gl, gp, gn, gf, gd, gu, gk and gq, and
   declared none of them; it held names_calc, names_tls and names_ptr whole too, naming calc, gtls and gptr undeclared
   (ci's checker refuses that shim: run=refused). Now held-refs reads the names the function's types write as the checker
   resolved them (each operation's results under its data), and an asm operand's typeof_unqual too: each object is the
   shim's as 865-D5 and item 7 rule (an internal one owned with its alias), and a function only a type names is the
   shim's as a callee is. One the shim may not own (gtls thread-local, gptr's initializer naming gtarget) or a function the
   Rust holds (calc) keeps the function from the shim, its asm statement outlined. held_types names held_param and libc's
   abs in types (both the shim's: still held). ci prints `32 5 7 7 11`.
   c2r-run: equal
   c2r-shim: static int gt = 5;
   c2r-shim: static long gs[2];
   c2r-shim: static short gc = 2;
   c2r-shim: static char ga[3];
   c2r-shim: static int gl = 4;
   c2r-shim: static double gp;
   c2r-shim: static int gn[4];
   c2r-shim: static int gf;
   c2r-shim: static unsigned gd;
   c2r-shim: static long gu;
   c2r-shim: static int gk[3];
   c2r-shim: static unsigned char gq;
   c2r-shim: return held_types(v);
   c2r-shim: return held_param(v);
   c2r-shim: _names_calc_0(
   c2r-shim: _names_tls_0(
   c2r-shim: _names_ptr_0(
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>

static int gt = 5;
static long gs[2];
static short gc = 2;
static char ga[3];
static int gl = 4;
static double gp;
static int gn[4];
static int gf;
static unsigned gd;
static long gu;
static int gk[3];
static unsigned char gq;
static __thread int gtls = 6;
static int gtarget = 8;
static int *gptr = &gtarget;

static int calc(int x) { return x * 3; }

/* a parameter's and the return type's typeof */
static __typeof__(gu) held_param(__typeof__(gu) v) {
  asm goto("jmp %l[out]" : : "r"(v) : : out);
  return 0;
out:
  return v + 1;
}

/* every other place a type can name an object or a function */
static int held_types(int v) {
  __typeof__(gt) w = v;                                  /* a local's type */
  long c = (__typeof__(gc))v;                            /* a cast's */
  int s = (int)(sizeof(__typeof__(gs)) / sizeof(long));  /* sizeof's type operand */
  int al = (int)_Alignof(__typeof__(ga));                /* alignof's */
  int cl = (__typeof__(gl)){v};                          /* a compound literal's */
  __typeof__(gp) *pp = 0;                                /* a typeof in a pointer */
  __typeof__(gn[0]) arr[2] = {1, 2};                     /* in an array */
  int (*fp)(__typeof__(gf)) = 0;                         /* in a function type */
  typedef __typeof__(gd) T;                              /* a typedef the function declares */
  T t = 1;
  __typeof_unqual__(gu) u = 3;                           /* typeof_unqual */
  int k = (int)sizeof(char[sizeof gk]);                  /* sizeof in an array type's size */
  __typeof__(abs(v)) r = 2;                              /* typeof of a call of libc's */
  __typeof__(held_param(v)) hp = 1;                      /* of a call of a function the shim holds */
  asm volatile("" : : "r"((__typeof_unqual__(gq))v));    /* an asm operand's cast */
  asm goto("jmp %l[y]" : : "r"(w) : : y);
  return 0;
y:
  return w + (int)c + s + al + cl + (pp == 0) + arr[1] + (fp == 0) + (int)t + (int)u + k + r + (int)hp;
}

/* typeof of a call of the unit's function the Rust holds */
static int names_calc(int v) {
  int z = v;
  __typeof__(calc(v)) r = 2;
  asm goto("jmp %l[out]" : : "r"(z) : : out);
  return 0;
out:
  return z + r;
}

/* a thread-local object, which the shim may not own */
static int names_tls(int v) {
  int z = v;
  __typeof__(gtls) q = 1;
  asm goto("jmp %l[out]" : : "r"(z) : : out);
  return 0;
out:
  return z + q;
}

/* an object whose initializer names another */
static int names_ptr(int v) {
  int z = v;
  __typeof__(gptr) p = 0;
  asm goto("jmp %l[out]" : : "r"(z) : : out);
  return 0;
out:
  return z + (p == 0);
}

int main(void) {
  int a = held_types(2);
  long b = held_param(4);
  int c = names_calc(5), d = names_tls(6), e = names_ptr(7) + calc(1);
  printf("%d %ld %d %d %d\n", a, b, c, d, e);
  return 0;
}
