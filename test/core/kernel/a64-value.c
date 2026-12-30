/* Values aarch64's calls pass alike by gcc and by rustc: scalars, records of up to 16 bytes, larger ones, 128 bits (kernel-arm64-c2r-1226, doc/core/SPEC.md
   §15.69). Judged as a64-layout.c: the C by the pinned gcc 15.2.0 on an arm64 host, the Rust as a text alone. */
/* c2r-text: extern "C" fn two_sum( */
/* c2r-text: extern "C" fn three_make( */
/* c2r-text: i128 */
typedef unsigned char u8;
typedef unsigned long u64;
struct one { u8 a, b, c; };
struct two { long a, b; };
struct three { long a, b, c; };
struct quad { __int128 v; };
union both { __int128 v; long w[2]; };
struct bits { unsigned int lo : 3, hi : 13; short s; };
struct none { };

long two_sum(int k, struct two t) { return k * (t.a - t.b); }
struct two two_make(long a, long b) { return (struct two){ b, a }; }
long three_sum(struct three t, int k) { t.a += k; return t.a * 100 + t.b * 10 + t.c; }
struct three three_make(long a, long b, long c) { return (struct three){ c, b, a }; }
struct one one_turn(struct one o) { return (struct one){ o.c, o.a, o.b }; }
struct bits bits_up(struct bits b) { b.hi++; b.s = -b.s; return b; }
__int128 mul(int k, __int128 v) { return v * k; }
struct quad quad_neg(int k, struct quad q) { q.v = -q.v - k; return q; }
union both both_swap(int k, union both u) { long t = u.w[0]; u.w[0] = u.w[1] + k; u.w[1] = t; return u; }
int after_none(struct none n, int k) { return k + (int)sizeof n; }
/* more than the eight registers x0 to x7 hold: a record of two words goes to the stack whole */
long spill(long a, long b, long c, long d, long e, long f, long g, struct two t, long h) { return a + b + c + d + e + f + g + 10 * t.a + 100 * t.b + 1000 * h; }
_Bool low(unsigned long v) { return v; }
short narrow(long v) { return v; }

static struct three kept;
void keep(struct three (*make)(long, long, long)) { kept = make(1, 2, 3); }
long kept_sum(void) { return three_sum(kept, 7); }
