/* Our own writing: hosted-vector.c's other side. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
typedef int v4i __attribute__((vector_size(16))); typedef float v4f __attribute__((vector_size(16))); typedef double v2d __attribute__((vector_size(16))); typedef unsigned char v16b __attribute__((vector_size(16)));
typedef __int128 v1t __attribute__((vector_size(16))); typedef short v4s __attribute__((vector_size(8))); typedef float v2f __attribute__((vector_size(8))); typedef long long v1l __attribute__((vector_size(8)));
typedef short v2s __attribute__((vector_size(4))); typedef double v1d __attribute__((vector_size(8)));
struct one { v4i v; }; struct pair { v4s a; int b; }; struct twins { v2f a, b; }; struct big { v2d v; int n; }; struct quad { _Float128 q; }; struct small { v2s a; float f; };
union whole { v4i v; int i; }; union part { v4i v; double d; }; union split { v4i v; double d[2]; }; union mixed { v4i v; float f[3]; };
v4i add(v4i, v4i); v4f scale(v4f, float); v2d turn(int, v2d, double, v2d, long); v16b bytes(v16b, unsigned char); v1t wide(v1t); v4s less(v4s, v2f, v1l); v2f halves(v4f); v2s few(v2s, int); v1d alone(v1d, int);
struct one one(struct one, int); struct pair pair(struct pair); struct twins twins(struct twins); struct big big(struct big, v4i); struct quad quad(struct quad, struct quad); struct small small(struct small);
union whole whole(union whole); union part part(union part); union split split(union split); union mixed mixed(union mixed);
v4i many(int i, v4i a, v4i b, v4i c, v4i d, v4i e, v4i f, v4i g, v4i h, int j, v4i k, double x, int l, int m, int n, int o, v4i p); int calls(v4i, v2d), variadic(v4i, v2d, struct one); long sums(int, ...);
static void show(const char *s, const void *p, int n) { const unsigned char *b = p; printf("%s ", s); for (int i = 0; i < n; i++) printf("%02x", b[i]); putchar('\n'); }
#define SHOW(e) do { __typeof__(e) x_ = e; show(#e, &x_, sizeof x_); } while (0)
v4i their_add(v4i a, v4i b) { show("a", &a, 16); show("b", &b, 16); return a - b * 3; } struct one their_one(struct one a, int k) { a.v[k] += 7; return a; } struct pair their_pair(struct pair a) { a.a *= 3; a.b += 1; return a; }
union split their_split(union split a) { double t = a.d[0]; a.d[0] = a.d[1]; a.d[1] = t + 4; return a; } struct quad their_quad(struct quad a, struct quad b) { show("qa", &a, 16); show("qb", &b, 16); return b; }
v4s their_less(v4s a, v2f b, v1l c) { return a - (short) b[1] + (short) c[0]; } v1d their_alone(v1d a, int i) { return a * (double) i; }
int looks(int k, v4i a, double d, const char *s) { printf("looks %d %d %g %s\n", k, a[3], d, s); return a[1] + k; } double weighs(v2d a, struct twins t) { return a[0] * 2 + a[1] + t.a[1] * 10 + t.b[0]; } void takes(v4i a, v4i *p) { *p = a + 1; }
v4i their_many(int i, v4i a, v4i b, v4i c, v4i d, v4i e, v4i f, v4i g, v4i h, int j, v4i k, double x, int l, int m, int n, int o, v4i p) { show("p", &p, 16); show("k", &k, 16); return a - b + c - d + e - f + g - h * i + k * j + (int) x + l * m - n * o + p; }
int their_sum(int n, ...) {
  va_list ap; va_start(ap, n); v4i a = va_arg(ap, v4i); show("va", &a, 16); int s = a[0];
  if (n == 9) { double x = va_arg(ap, double); v2d d = va_arg(ap, v2d); int k = va_arg(ap, int); struct one o = va_arg(ap, struct one); v4s h = va_arg(ap, v4s); v4i b = va_arg(ap, v4i); v2d e = va_arg(ap, v2d); v4i c = va_arg(ap, v4i); int m = va_arg(ap, int); v4i f = va_arg(ap, v4i); double y = va_arg(ap, double);
    printf("%g %g %g %d %d %d %d %g %d %d %d %g\n", x, d[0], d[1], k, o.v[3], h[2], b[1], e[1], c[2], m, f[3], y); }
  va_end(ap); return s + n;
}
struct quad quads[2] = { { 1 }, { -2.5 } };
int main(void) {
  v4i a = { 1, -2, 300, 4000000 }, b = { 5, 6, 7, 8 }; v2d d = { 1.5, -2.25 }, e = { 1e10, 3 }; v4f f = { 1, 2.5f, -3, 4 }; v16b c; memset(&c, 0x5a, 16); v1t w = { ((__int128) 5 << 100) + 77 }; struct one o = { { 9, 8, 7, 6 } };
  SHOW(add(a, b)); SHOW(scale(f, 1.5f)); SHOW(turn(3, d, 2.5, e, 9)); SHOW(bytes(c, 201)); SHOW(wide(w)); SHOW(less((v4s) { 1, 2, 3, 4 }, (v2f) { 1, 2 }, (v1l) { 5 })); SHOW(halves(f)); SHOW(few((v2s) { 3, -4 }, 5)); SHOW(alone((v1d) { 2.5 }, 3));
  SHOW(one(o, 6)); SHOW(pair((struct pair) { { 1, 2, 3, 4 }, 21 }).a); SHOW(pair((struct pair) { { 1, 2, 3, 4 }, 21 }).b); SHOW(twins((struct twins) { { 1, 2 }, { 3, 4 } })); SHOW(big((struct big) { d, 4 }, b).v); SHOW(big((struct big) { d, 4 }, b).n); SHOW(quad((struct quad) { 1.25 }, (struct quad) { -7 }));
  SHOW(small((struct small) { { 1, 2 }, 5 })); SHOW(whole((union whole) { a })); SHOW(part((union part) { b })); SHOW(split((union split) { .d = { 1.5, 2.5 } })); SHOW(mixed((union mixed) { b }));
  SHOW(many(1, a, b, a, b, a, b, a, b, 2, a, 3.5, 4, 5, 6, 7, b)); printf("%d\n", calls(a, d)); printf("%d\n", variadic(a, d, o));
  printf("%ld\n", sums(4, a, 2, o, 1.25, (v4s) { 1, 2, 3, 4 }, b, 3, o, 2.25, (v4s) { 5, 6, 7, 8 }, a, 4, o, 3.25, (v4s) { 1, 1, 1, 1 }, b, 5, o, 4.25, (v4s) { 2, 2, 2, 2 }));
  return 0;
}
