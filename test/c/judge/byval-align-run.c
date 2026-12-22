/* c-byval-1222: an object aligned above 16 (6.7.6's alignment, GNU's aligned attribute, a 32-byte vector) passed by value, returned, read by
   va_arg, or made as a temporary, as gcc 15.2 does. ci's frames are 16-aligned: such an object's address is rounded up when it is used,
   and a parameter's bytes were stored at the address not rounded, so that f (1, t) read 0 for t.x and every other member.
   Each check runs with the stack at eight offsets, 16 bytes apart: at some of them the unrounded address was right.
   Status 0 when ci agrees with gcc 15.2 (x86-64, -O0 and -O2, 2026-12-22), else the first check that failed (no output: no libc). */
typedef unsigned long ul;
typedef __builtin_va_list va_list;
static int fails, n;
#define V(got, want) check((ul) (got), (ul) (want))
#define A(p, al) check((ul) (p) & ((al) - 1), 0)
static __attribute__((noinline)) void check(ul got, ul want) { n++; if (got != want && !fails) fails = n; }

struct T { _Alignas(32) ul x; char c[40]; };
struct T64 { _Alignas(64) ul x; char c[3]; };
struct U { int k; struct T a[2]; };
union W { int i; struct T t; };
struct E16 { _Alignas(16) ul x; char c[40]; };
typedef int I32 __attribute__((aligned(32)));
typedef double D32 __attribute__((aligned(32)));
typedef long double L64 __attribute__((aligned(64)));
typedef __int128 Q32 __attribute__((aligned(32)));
typedef int v8 __attribute__((vector_size(32)));
typedef int v16 __attribute__((vector_size(64)));
#define N __attribute__((noinline)) static

static struct T mk(ul x) { struct T t = { x, { 0 } }; t.c[7] = x + 1; t.c[39] = x + 2; return t; }
#define T_(t, v) do { A(&(t), 32); V((t).x, v); V((t).c[7], (v) + 1); V((t).c[39], (v) + 2); } while (0)

/* a parameter: alone, after another, two around a wide one, of 64 bytes' alignment, in a structure, a union, unnamed */
N void one(struct T t) { T_(t, 11); }
N void two(int a, struct T t, __int128 w, struct T u, int b) { V(a, 1); T_(t, 11); V(w >> 64, 77); T_(u, 21); V(b, 2); }
N void big(int a, struct T64 t, char b) { A(&t, 64); V(t.x, 5); V(t.c[2], 6); V(b, 7); }
N void in(struct U u, int b) { A(&u, 32); V(u.k, 3); T_(u.a[0], 11); T_(u.a[1], 21); V(b, 4); }
N void un(int a, union W w) { T_(w.t, 11); }
N void unnamed(int a, struct T, struct T u, int b) { T_(u, 21); V(b, 2); }
struct B17 { char c[17]; };
N void bytes(char a, struct B17 t, struct B17 u, char b) { A(&t, 8); A(&u, 8); V(t.c[16], 6); V(u.c[16], 7); V(b, 2); }
N void plain(int a, struct E16 t, struct T u) { A(&t, 16); V(t.x, 8); V(t.c[39], 9); T_(u, 11); }
/* K&R's definition */
N void kr(a, t, b) char a; struct T t; short b; { V(a, 1); T_(t, 11); V(b, 2); }
/* the parameter is the callee's own; recursion keeps each one */
N ul own(struct T t) { t.x += 100; t.c[7]++; A(&t, 32); return t.x + t.c[7]; }
N ul rec(int d, struct T t) { struct T s = t; s.x++; ul r = d ? rec(d - 1, s) : 0; V(t.x, 11 + (3 - d)); V(t.c[39], 13); return r + t.x; }
/* a scalar, a wide scalar and a vector of a type aligned above 16, their address taken */
N void sc(int a, I32 i, D32 d, L64 l, Q32 q) { int *pi = &i; double *pd = &d; long double *pl = &l; __int128 *pq = &q;
  A(pi, 32); A(pd, 32); A(pl, 64); A(pq, 32); V(*pi, 31); V(*pd * 2, 65); V(*pl * 4, 135); V(*pq >> 64, 7); V(*pq, 8); }
N void vec(int a, v8 v, v16 w, int b) { v8 *p = &v; A(p, 32); A(&w, 64); for (int i = 0; i < 8; i++) V((*p)[i], i + 1); for (int i = 0; i < 16; i++) V(w[i], i + 100); V(b, 2); }
/* the result: a hidden one, a parameter returned, a member of a call's temporary */
N struct T back(int a, struct T t) { t.x += a; return t; }
N struct U wrap(struct T a, struct T b) { struct U u = { 3, { a, b } }; return u; }
/* the variadic ones: named, then va_arg's */
N void va(int k, struct T t, ...) { va_list ap; __builtin_va_start(ap, t); T_(t, 11); V(__builtin_va_arg(ap, int), 21);
  struct T u = __builtin_va_arg(ap, struct T); T_(u, 21); V(__builtin_va_arg(ap, double) * 2, 5); V(__builtin_va_arg(ap, struct T).c[7], 32);
  struct U w = __builtin_va_arg(ap, struct U); T_(w.a[1], 21); V(__builtin_va_arg(ap, int), 22); __builtin_va_end(ap); }
N void pass(int k, va_list ap) { struct T u = __builtin_va_arg(ap, struct T); T_(u, 11); V(__builtin_va_arg(ap, int), k); }
N void vap(int k, ...) { va_list ap; __builtin_va_start(ap, k); pass(k, ap); __builtin_va_end(ap); }
/* nested functions: a parent's parameter, their own */
N void nest(int a, struct T t) {
  void reads(void) { T_(t, 11); t.x = 50; }
  ul takes(struct T u, int b) { T_(u, 21); return u.x + t.x + b; }
  struct T gives(void) { return t; }
  reads(); V(t.x, 50); V(takes(mk(21), 2), 73); V(gives().x, 50); V(gives().c[7], 12); }
/* temporaries: a compound literal, a statement expression's value, a conditional's, a call's; a VLA and alloca */
N void temps(int k) {
  struct T *p = &(struct T) { 11, { [7] = 12, [39] = 13 } }; T_(*p, 11);
  one(((struct T) { 11, { [7] = 12, [39] = 13 } })); one(({ struct T v = mk(11); v; })); one(k ? mk(11) : mk(21)); one((0, mk(11)));
  V(({ struct T v = mk(11); v; }).c[7], 12); V(mk(11).c[39], 13); V(back(1, mk(11)).x, 12); V(wrap(mk(11), mk(21)).a[1].c[7], 22);
  struct T arr[3] = { mk(11), mk(21), mk(31) }; T_(arr[2], 31); one(arr[0]); two(1, arr[0], (__int128) 77 << 64, arr[1], 2);
  struct T w[k + 1]; w[k] = mk(11); w[0] = mk(21); T_(w[k], 11); T_(w[0], 21); one(w[k]);
  for (int i = 1; i < 4; i++) { struct T y[i]; char z[i * 16]; z[0] = 1; y[i - 1] = mk(i); T_(y[i - 1], i); A(z, 16); }
  char *q = __builtin_alloca_with_align(48, 512); A(q, 64); for (int i = 0; i < 48; i++) q[i] = i; T_(arr[1], 21); V(q[47], 47);
  __attribute__((aligned(128))) int x = 9; A(&x, 128); V(x, 9); }

N void all(void) {
  struct T t = mk(11), u = mk(21);
  struct T64 b = { 5, { 0, 0, 6 } };
  struct U s = { 3, { t, u } };
  union W w; w.t = t;
  struct E16 e = { 8, { [39] = 9 } };
  one(t); two(1, t, (__int128) 77 << 64 | 5, u, 2); big(1, b, 7); in(s, 4); un(1, w); unnamed(1, t, u, 2); plain(1, e, t); kr(1, t, 2);
  V(own(t), 124); V(t.x, 11); V(rec(3, t), 11 + 12 + 13 + 14);
  void (*volatile fp)(int, struct T, __int128, struct T, int) = two; fp(1, t, (__int128) 77 << 64, u, 2);
  sc(1, 31, 32.5, 33.75L, (__int128) 7 << 64 | 8);
  vec(1, (v8) { 1, 2, 3, 4, 5, 6, 7, 8 }, (v16) { 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115 }, 2);
  struct B17 b1 = { { [16] = 6 } }, b2 = { { [16] = 7 } }; bytes(1, b1, b2, 2);
  t = back(1, back(2, t)); V(t.x, 14); t.x = 11; T_(t, 11);
  s = wrap(u, t); T_(s.a[0], 21); T_(s.a[1], 11); V(s.k, 3); s = wrap(t, u);
  va(1, t, 21, u, 2.5, mk(31), s, 22); vap(6, t, 6);
  nest(1, t); temps(2);
}

int main(void) {
  for (int i = 0; i < 8; i++) { volatile char *p = __builtin_alloca(16); p[0] = 1; all(); }
  return fails > 255 ? 255 : fails;
}
