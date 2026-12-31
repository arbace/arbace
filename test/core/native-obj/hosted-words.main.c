/* Our own writing: the other side of hosted-words.c. */
#include <stdarg.h>
#include <stdio.h>
#ifdef __aarch64__
typedef long double __float128;
#endif
struct tail { float f; int none[0]; };
struct floats { float f; float none[0]; };
struct two { float a, b, c; struct { int k; float g; } none[0]; };
struct split { float a; struct { float f; int k; } none[0]; };
struct inner { float a; struct { short none[0][2]; } in; };
_Complex long double ours(long double, int); long double asked(long double); long passed(int, double, ...); double once(double *);
struct far { int f; struct { int x[6]; } n[0]; }; struct near { int f; struct { int x[3]; } n[0]; }; struct wide { long f; struct { int x[6]; } n[0]; }; struct rows { float f; char n[0][13]; };
int fars(int, struct far, int, struct near, struct wide, struct rows); struct far give_far(int);
float tail(struct tail); struct tail give_tail(float); float floats(struct floats, struct tail); float two(struct two); float split(struct split); float inner(struct inner); float give(float);
_Complex long double theirs(long double a, int k) { return a - k + (a / k) * 1.0il; }
long sums(int n, va_list l) { __float128 s = 0; while (n--) s = s * 10 + va_arg(l, __float128); return (long) s; }
float take(struct tail a, struct two b, struct split c, struct inner d) { return a.f + b.a * 2 + b.b * 3 + b.c * 5 + c.a * 7 + d.a * 11; }
struct five { long v[5]; };
long kept(const struct five *); long spoiled(struct five);
long spoil(struct five a) { long r = a.v[0] + a.v[4]; volatile long *q = a.v; q[0] = 8; q[4] = 8; return r + q[4]; }
int main(void) {
  _Complex long double c = ours(2.5L, 4); double q[3] = { 1.5, 7, 3 }; struct tail t = { 2.5f }; struct floats f = { 1.5f }; struct two w = { 1, 2, 3 }; struct split s = { 4.5f }; struct inner i = { 5.5f };
  printf("%Lg %Lg %Lg\n", __real__ c, __imag__ c, asked(7.5L));
  printf("%ld %g\n", passed(3, 1.0, (__float128) 1, (__float128) 7, (__float128) 3), once(q));
  printf("%g %g %g %g %g %g %g\n", tail(t), give_tail(6.5f).f, floats(f, t), two(w), split(s), inner(i), give(0.5f));
  { struct five a = { { 1, 2, 3, 4, 5 } }; long k = kept(&a), r = spoiled(a); printf("%ld %ld %ld %ld\n", k, r, a.v[0], a.v[4]); }
  { struct far f = { 2 }; struct near n = { 4 }; struct wide w = { 5 }; struct rows r = { 6 }; printf("%d %d\n", fars(1, f, 3, n, w, r), give_far(9).f); } return 0;
}
