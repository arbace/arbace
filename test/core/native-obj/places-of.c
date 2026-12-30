/* Our own writing (knative-1226): where a value goes in a call by a convention of eight registers, one of an even pair, and copies by address.
 * nobj-opts: -mno-sse
 * nobj-mutant-arm64: aggr-even
 * nobj-mutant-arm64: aggr-late
 * nobj-mutant-arm64: aggr-split
 * nobj-mutant-arm64: aggr-shared
 * nobj-mutant-arm64: aggr-hidden
 * nobj-mutant-arm64: aggr-pair
 * nobj-mutant-arm64: va-first
 * nobj-mutant-arm64: va-stack
 * nobj-mutant-arm64: va-save
 */
struct two { long a, b; }; struct big { long a[3]; int z; }; struct odd { char c[11]; }; struct wide { __int128 w; }; struct none { };
union either { __int128 w; char c[3]; };
extern long theirs_two(int, struct two, int, long, long, int, struct two, int, int), theirs_big(struct big, int, struct big), theirs_wide(int, struct wide, int, __int128, int, int, struct wide, int);
extern struct big theirs_make(int, long); extern struct two theirs_pair(long); extern struct odd theirs_odd(struct odd, int);
/* seven words, then a pair that no longer fits, then one that would */
long two(int x, struct two p, int y, long u, long v, int o, struct two q, int z, int w) { return x + 2 * p.a + 3 * p.b + 5 * y + 7 * u + 11 * v + 31 * o + 13 * q.a + 17 * q.b + 19 * z + 23L * w; }
long big(struct big p, int k, struct big q) { p.a[1] += k; q.a[0] *= p.a[1]; p.z++; return p.a[0] + p.a[1] * 3 + q.a[0] + q.a[2] + p.z - q.z; }
long wide(int x, struct wide p, int y, __int128 q, int z, int w, struct wide r, int v) { return x + 3 * (long)p.w + 5 * y + 7 * (long)(q >> 64) + 11 * (long)q + 13 * z + 17 * w + 19 * (long)r.w + 23 * (long)(r.w >> 64) + 29L * v; }
struct big make(int k, long v) { struct big r = { { k, v, k * v }, -k }; return r; }
struct two pair(long v) { struct two r = { v + 1, v * v }; return r; }
struct odd odd(struct odd o, int at) { o.c[at] = '#'; return o; }
long ask_two(long s) { struct two p = { s, s + 1 }, q = { s * 2, s * 3 }; return theirs_two(1, p, 2, 3, 4, 8, q, 5, 6) - two(1, p, 2, 3, 4, 8, q, 5, 6); }
long ask_big(long s) { struct big p = { { s, s + 1, s + 2 }, 9 }, q = make(3, s); long r = theirs_big(p, 4, q); return r * 100 + p.a[1] + p.z + q.a[0]; }
long ask_wide(long s) { struct wide p = { s }, r = { ((__int128)s << 64) | 5 }; return theirs_wide(1, p, 2, r.w + 1, 3, 4, r, 6); }
long ask_make(long s) { struct big (*f)(int, long) = s & 1 ? theirs_make : make; struct big r = f(7, s); return r.a[0] + r.a[1] + r.a[2] * 1000 + r.z; }
long ask_pair(long s) { struct two (*f)(long) = s & 1 ? theirs_pair : pair; return f(s).a * 1000 + theirs_pair(s).b; }
int ask_odd(int at) { struct odd o = { "0123456789" }; o = theirs_odd(odd(o, at), at + 1); return o.c[at] * 256 + o.c[at + 1] + o.c[0]; }
/* i an int, l a long, 2 a pair, B a big one, w a wide one, e the union, 0 the empty one */
static long walk(const char *f, __builtin_va_list ap)
{
	long r = 0;
	for (; *f; f++) {
		r *= 3;
		if (*f == 'i') r += __builtin_va_arg(ap, int); else if (*f == 'l') r += __builtin_va_arg(ap, long);
		else if (*f == '2') { struct two t = __builtin_va_arg(ap, struct two); r += t.a - 2 * t.b; }
		else if (*f == 'B') { struct big t = __builtin_va_arg(ap, struct big); r += t.a[0] + 5 * t.a[2] + t.z; }
		else if (*f == 'w') { __int128 t = __builtin_va_arg(ap, __int128); r += (long)t + 7 * (long)(t >> 64); }
		else if (*f == 'e') { union either t = __builtin_va_arg(ap, union either); r += t.c[1]; }
		else if (*f == '0') (void)__builtin_va_arg(ap, struct none);
	}
	return r;
}
long all(const char *f, ...) { __builtin_va_list a, b; __builtin_va_start(a, f); __builtin_va_copy(b, a); long r = walk(f, a) - 1; r = r * 2 + walk(f, b); __builtin_va_end(b); __builtin_va_end(a); return r; }
long later(int k, struct two p, const char *f, ...) { __builtin_va_list a; __builtin_va_start(a, f); long r = walk(f, a) + k + p.b; __builtin_va_end(a); return r; }
extern long theirs_all(const char *, ...);
long ask_all(long s) { struct two p = { s, 2 }; struct big b = { { s, 1, 4 }, 8 }; return theirs_all("i2lB2iw", 5, p, s, b, p, -6, (__int128)s << 60); }
