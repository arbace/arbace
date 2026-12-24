// cpp-loud-1224: classes aligned at 16 bytes and more through an ellipsis and as parameters on the stack (x86-64 psABI 3.2.3, 3.5.7)
typedef __builtin_va_list va_list;
#define va_start __builtin_va_start
#define va_arg __builtin_va_arg
#define va_end __builtin_va_end
extern "C" int printf(const char *, ...);
struct L { long double x; }; struct P { char c; long l; }; struct alignas(16) Q { int a[2]; }; struct alignas(32) A32 { int v[8]; }; struct alignas(64) A64 { int v[4]; };
int vl(int n, ...) { va_list ap; va_start(ap, n); int r = 0; for (int i = 0; i < n; i++) r += va_arg(ap, int); L x = va_arg(ap, L); r = r * 10 + int(x.x); r = r * 10 + va_arg(ap, int); va_end(ap); return r; }
int vq(int n, ...) { va_list ap; va_start(ap, n); int r = 0; for (int i = 0; i < n; i++) r += va_arg(ap, int); Q x = va_arg(ap, Q); r = r * 10 + x.a[1]; r = r * 10 + va_arg(ap, int); va_end(ap); return r; }
int v6(int n, ...) { va_list ap; va_start(ap, n); int r = 0; for (int i = 0; i < n; i++) r += va_arg(ap, int); A64 x = va_arg(ap, A64); r = r * 10 + x.v[3]; A32 y = va_arg(ap, A32); r = r * 10 + y.v[7]; r = r * 10 + va_arg(ap, int); va_end(ap); return r; }
__attribute__((noinline)) int f(int a, A32 b, int c, int d, int e, int g, int h, int i, A64 j, L k, P l, int m) { return a + b.v[7] * 10 + i * 100 + j.v[3] * 1000 + int(k.x) * 10000 + int(l.l) * 100000 + m * 1000000 + ((unsigned long)&b % 32 + (unsigned long)&j % 64); }
int main() { L l{3}; P p{4, 5}; Q q{{1, 7}}; A32 a{{0, 0, 0, 0, 0, 0, 0, 8}}; A64 b{{0, 0, 0, 2}};
printf("%d %d %d\n", vl(1, 1, l, 9), vl(6, 1, 1, 1, 1, 1, 1, l, 9), vl(8, 1, 1, 1, 1, 1, 1, 1, 1, l, 9));
printf("%d %d %d\n", vq(1, 1, q, 9), vq(4, 1, 1, 1, 1, q, 9), vq(6, 1, 1, 1, 1, 1, 1, q, 9)); printf("%d %d %d\n", v6(1, 1, b, a, 9), v6(6, 1, 1, 1, 1, 1, 1, b, a, 9), v6(7, 1, 1, 1, 1, 1, 1, 1, b, a, 9));
printf("%d\n", f(1, a, 3, 4, 5, 6, 7, 8, b, l, p, 7)); }

