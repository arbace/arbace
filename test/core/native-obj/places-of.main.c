/* Our own writing: places-of.c's other side, the other compiler's. */
#include <stdio.h>
struct two { long a, b; }; struct big { long a[3]; int z; }; struct odd { char c[11]; }; struct wide { __int128 w; }; struct none { };
union either { __int128 w; char c[3]; };
long two(int, struct two, int, long, long, int, struct two, int, int), big(struct big, int, struct big), wide(int, struct wide, int, __int128, int, int, struct wide, int);
struct big make(int, long); struct two pair(long); struct odd odd(struct odd, int);
long ask_two(long), ask_big(long), ask_wide(long), ask_make(long), ask_pair(long), ask_all(long), all(const char *, ...), later(int, struct two, const char *, ...); int ask_odd(int);
long theirs_two(int x, struct two p, int y, long u, long v, int o, struct two q, int z, int w) { return x + 2 * p.a + 3 * p.b + 5 * y + 7 * u + 11 * v + 31 * o + 13 * q.a + 17 * q.b + 19 * z + 23L * w + 1000; }
long theirs_big(struct big p, int k, struct big q) { long r = p.a[0] + 2 * p.a[1] + 3 * p.a[2] + 5 * p.z + 7 * k + 11 * q.a[2] + 13 * q.z; p.a[1] = 77; q.a[0] = 78; p.z = 79; __asm__ volatile("" : : "m"(p), "m"(q)); return r; }
long theirs_wide(int x, struct wide p, int y, __int128 q, int z, int w, struct wide r, int v) { return x + 3 * (long)p.w + 5 * y + 7 * (long)(q >> 64) + 11 * (long)q + 13 * z + 17 * w + 19 * (long)r.w + 23 * (long)(r.w >> 64) + 29L * v; }
struct big theirs_make(int k, long v) { struct big r = { { v, k, v - k }, 3 * k }; return r; }
struct two theirs_pair(long v) { struct two r = { v - 1, v * 5 }; return r; }
struct odd theirs_odd(struct odd o, int at) { o.c[at] = '%'; return o; }
long theirs_all(const char *f, ...)
{
	__builtin_va_list ap; long r = 0; __builtin_va_start(ap, f);
	r = __builtin_va_arg(ap, int); struct two p = __builtin_va_arg(ap, struct two); r = r * 3 + p.a + 7 * p.b; r = r * 3 + __builtin_va_arg(ap, long);
	struct big b = __builtin_va_arg(ap, struct big); r = r * 3 + b.a[0] + b.a[2] * b.z; p = __builtin_va_arg(ap, struct two); r = r * 3 + p.a - p.b; r = r * 3 + __builtin_va_arg(ap, int);
	__int128 w = __builtin_va_arg(ap, __int128); r = r * 3 + (long)w + 7 * (long)(w >> 64); __builtin_va_end(ap); return r;
}
int main(void)
{
	struct two p = { 101, -7 }, q = { 13, 99 }; struct big b = { { 4, 5, 6 }, 7 }, c = { { -8, 9, 10 }, 11 }; struct wide w = { ((__int128)3 << 64) + 9 }, v = { 21 }; struct odd o = { "abcdefghij" }; union either e = { .c = "XYZ" }; struct none n;
	printf("%ld %ld %ld\n", two(1, p, 2, 3, 4, 8, q, 5, 6), big(b, 12, c), wide(1, w, 2, v.w << 60, 3, 4, w, 5));
	b = make(6, 70); p = pair(12); o = odd(o, 4); printf("%ld %ld %ld %d %ld %ld %.10s\n", b.a[0], b.a[1], b.a[2], b.z, p.a, p.b, o.c);
	for (long s = 3; s < 5; s++) printf("%ld %ld %ld %ld %ld %d %ld\n", ask_two(s), ask_big(s), ask_wide(s), ask_make(s), ask_pair(s), ask_odd(s), ask_all(s));
	printf("%ld\n", all("iiiiiiiiii", 1, 2, 3, 4, 5, 6, 7, 8, 9, 10));
	printf("%ld\n", all("iiiiii2ii2", 1, 2, 3, 4, 5, 6, p, 8, 9, q)); /* a pair that finds one register left */
	printf("%ld\n", all("iwlwiiew", 1, w.w, 2L, v.w, 3, 4, e, w.w)); printf("%ld\n", all("0B20lBiBlB2", n, b, p, n, 5L, c, 6, b, 7L, c, q));
	printf("%ld\n", later(4, q, "lliiB2w", 5L, 6L, 7, 8, b, p, v.w));
	return 0;
}
