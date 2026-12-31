/* Our own writing: what an ordinary object of arm64 takes from the shared builder: structures that end in arrays of no elements by value, among other arguments, static
 * constants of 16 bytes, and the size of a trailing array under the last word on it.
 * nobj-opts-arm64: -fstrict-flex-arrays=3 -fstrict-flex-arrays=0
 * nobj-regs: body
 * nobj-mutant-arm64: strict-first
 */
typedef __int128 wide; typedef unsigned __int128 uwide;
struct crate { int f; struct { int x[6]; } n[0]; }; struct small { int f; struct { int x[3]; } n[0]; };
struct chest { long f; struct { int x[6]; } n[0]; }; struct pair { long a; int b; struct { long x[5]; } n[0]; }; struct three { long a[3]; struct { long x[5]; } n[0]; };
struct lone { struct { long x[5]; } n[0]; }; struct holds { struct crate c; int g; }; struct tail { int n; int v[1]; };
long crates(int a, struct crate c, int b, struct small s, struct chest h, struct pair p, struct three t, int z) {
  return a + 3L * c.f + 5L * b + 7L * s.f + 11 * h.f + 13 * p.a + 17L * p.b + 19 * t.a[0] + 23 * t.a[2] + 29L * z; }
long lone(int a, struct lone l, int b) { return a * 10L + b; }
long holds(struct holds h, long k, struct holds *w) { *w = h; return h.c.f * 100L + h.g + k; }
struct crate give_crate(int k) { struct crate c = { k * 3 }; return c; }
struct pair give_pair(long k) { struct pair p = { k, (int) k + 1 }; return p; }
extern long asks(int, struct crate, struct pair, struct chest, int);
long ask(int k) { struct crate c = { k }; struct pair p = { k + 1, k + 2 }; struct chest h = { k + 3 }; return asks(k, c, p, h, k + 4); }
wide few = -5; uwide most = ~(uwide) 0; wide far = (wide) 7 << 90; static const uwide mixed = ((uwide) 0x0123456789abcdefUL << 64) | 0xfedcba9876543210UL;
wide row[3] = { -1, (wide) 1 << 64, (wide) 0x8000000000000000UL }; struct { char c; wide w; short s; } kept = { 1, -((wide) 3 << 70), 2 };
unsigned long high = (unsigned long) (((uwide) 9 << 100) >> 98); int less = (wide) -1 < (wide) 1, more = (uwide) -1 > (uwide) 1; long part = (long) ((-(wide) 1000 * 1000000007) / 13);
uwide mix(int k) { return k ? mixed : most; }
int trailing(struct tail *t) { return (int) __builtin_object_size(t->v, 1); }
