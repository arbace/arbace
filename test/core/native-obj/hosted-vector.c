/* Our own writing: vectors of 8 and 16 bytes by value, alone and in structures and unions: taken, given back, handed on, past the last register, through pointers, to and in variadic functions.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: vector-apart
 * nobj-mutant: vector-low
 */
#include <stdarg.h>
typedef int v4i __attribute__((vector_size(16))); typedef float v4f __attribute__((vector_size(16))); typedef double v2d __attribute__((vector_size(16))); typedef unsigned char v16b __attribute__((vector_size(16)));
typedef __int128 v1t __attribute__((vector_size(16))); typedef short v4s __attribute__((vector_size(8))); typedef float v2f __attribute__((vector_size(8))); typedef long long v1l __attribute__((vector_size(8)));
typedef short v2s __attribute__((vector_size(4))); typedef double v1d __attribute__((vector_size(8)));
struct one { v4i v; }; struct pair { v4s a; int b; }; struct twins { v2f a, b; }; struct big { v2d v; int n; }; struct quad { _Float128 q; }; struct small { v2s a; float f; };
union whole { v4i v; int i; }; union part { v4i v; double d; }; union split { v4i v; double d[2]; }; union mixed { v4i v; float f[3]; };

v4i add(v4i a, v4i b) { return a + b; }
v4f scale(v4f a, float by) { return a * by; }
v2d turn(int i, v2d a, double x, v2d b, long j) { return (v2d) { a[1] + i, b[0] * x + j }; }
v16b bytes(v16b a, unsigned char k) { a[k & 15] ^= k; return a; }
v1t wide(v1t a) { return a + a; }
v4s less(v4s a, v2f b, v1l c) { return a - (v4s) b + (short) c[0]; }
v2f halves(v4f a) { return (v2f) { a[0] + a[1], a[2] + a[3] }; }
v2s few(v2s a, int i) { return a * (short) i; }
v1d alone(v1d a, int i) { return a * (double) i; }
struct one one(struct one a, int k) { a.v[k & 3]++; return a; }
struct pair pair(struct pair a) { a.a += 1; a.b *= 2; return a; }
struct twins twins(struct twins a) { return (struct twins) { a.b, a.a }; }
struct big big(struct big a, v4i b) { a.v[0] += b[1]; a.n += b[3]; return a; }
struct quad quad(struct quad a, struct quad b) { return ((long *) &a)[1] < 0 ? a : b; }
struct small small(struct small a) { a.a += 3; a.f /= 2; return a; }
union whole whole(union whole a) { a.v[3] -= a.i; return a; }
union part part(union part a) { a.v[2] ^= 5; return a; }
union split split(union split a) { a.d[1] += a.d[0]; return a; }
union mixed mixed(union mixed a) { a.v[3] += 9; return a; }
/* the ninth goes by the stack, on 16 bytes; an integer and a float find their registers all the same */
v4i many(int i, v4i a, v4i b, v4i c, v4i d, v4i e, v4i f, v4i g, v4i h, int j, v4i k, double x, int l, int m, int n, int o, v4i p) { return a - b + c - d + e - f + g - h * i + k * j + (int) x + l * m - n * o + p; }

extern v4i their_add(v4i, v4i); extern struct one their_one(struct one, int); extern struct pair their_pair(struct pair); extern union split their_split(union split); extern struct quad their_quad(struct quad, struct quad), quads[2];
extern int their_sum(int n, ...); extern v4s their_less(v4s, v2f, v1l); extern v1d their_alone(v1d, int); extern int looks(int, v4i, double, const char *); extern double weighs(v2d, struct twins); extern void takes(v4i, v4i *);
extern v4i their_many(int i, v4i a, v4i b, v4i c, v4i d, v4i e, v4i f, v4i g, v4i h, int j, v4i k, double x, int l, int m, int n, int o, v4i p);
v4i (*by)(v4i, v4i) = their_add; int (*asks)(int, v4i, double, const char *) = looks;
int calls(v4i a, v2d d) {
  v4i s = their_add(a, a + 1) * their_one((struct one) { a }, 2).v; struct pair p = their_pair((struct pair) { { 1, 2, 3, 4 }, 5 }); union split u = their_split((union split) { .d = { 1.5, 2.5 } });
  s += by(s, a) + their_many(2, a, s, a, a, s, a, s, a, 3, s, 2.5, 1, 2, 3, 4, a + 5); takes(s, &s);
  v4s q = their_less((v4s) { 9, 8, 7, 6 }, (v2f) { 1, 2 }, (v1l) { 4 }); struct quad z = their_quad(quads[0], quads[1]); long long *w = (long long *) &z;
  return s[0] + 3 * s[1] + 5 * s[2] + 7 * s[3] + p.a[3] * p.b + (int) (u.d[0] * u.d[1]) + q[2] + (int) (w[1] >> 40) + (int) their_alone((v1d) { 3 }, 4)[0] + looks(3, a, 2.5, "ab") * asks(1, s, 0.5, "c") + (int) weighs(d, (struct twins) { { 1, 2 }, { 3, 4 } });
}
int variadic(v4i a, v2d d, struct one o) { return their_sum(9, a, 1.5, d, 3, o, (v4s) { 1, 2, 3, 4 }, a, d, a, 4, a, 2.5) + their_sum(1, a); }
long sums(int n, ...) {
  va_list ap, aq; long s = 0; va_start(ap, n); va_copy(aq, ap);
  for (int i = 0; i < n; i++) { v4i a = va_arg(ap, v4i); int k = va_arg(ap, int); struct one o = va_arg(ap, struct one); double d = va_arg(ap, double); v4s h = va_arg(ap, v4s); s = s * 3 + a[0] + a[3] * k + o.v[1] - o.v[2] + (long) (d * 4) + h[3]; }
  v4i b = va_arg(aq, v4i); va_end(aq); va_end(ap); return s * 10 + b[2];
}
