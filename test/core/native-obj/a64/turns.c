/* Our own writing (knative-1226): in which order a call's arguments and its callee are evaluated: from left to right here, the callee first.
 * nobj-mutant: args-turn
 */
struct two { long a, b; }; struct big { long a[4]; }; typedef int (*fn)(int, int, int); struct ops { fn f; } ops;
extern int say(int), three(int, int, int), other(int, int, int), nine(int, int, int, int, int, int, int, int, int), hasp(struct two, int, struct two), hasb(int, struct big, int), many(const char *, ...); extern fn pick(int);
static int c; static struct two sp; static struct big sb; long into[4];
static int set(int *p, int k) { say(9); *p = k; return k; }
static int turn(int k) { say(k); ops.f = other; return k; }
static inline __attribute__((always_inline)) int inl(int x, int y, int z) { return three(x, y, z); }
int plain(void) { return three(say(1), say(2), say(3)) + nine(say(1), 2, say(3), say(4), 5, say(6), say(7), say(8), say(9)); }
int laid(void) { return inl(say(1), say(2), say(3)) + many("", say(1), say(2), say(3)); }
int picked(void) { ops.f = three; return pick(0)(say(1), say(2), say(3)) + ops.f(turn(1), say(2), say(3)) + ops.f(turn(1), 2, 3); }
int between(void) { c = 1; int r = three(c, set(&c, 5), c); c = 1; r = r * 10 + three(c, 7, set(&c, 6)); c = 1; return r * 10 + three(c++, c++, c); }
int parts(void) { sp.a = 1; sb.a[0] = 1; int k; int r = hasp(sp, set((int *)&sp.a, 4), sp); return r + hasb(set((int *)&sb.a[0], 3), sb, set((int *)&sb.a[0], 8)); }
void stored(int i) { into[i] = three(say(4), say(5), say(6)); *(int *)&into[3] = ops.f(say(1), say(2), 3); }
/* so are __builtin_expect's, where the effect of the second is kept: arm64's gcc alone, x86-64's reads the first after it (15.2, 16.2) */
int guess(void) { c = 4; int r = (int) __builtin_expect(say(1) + say(2), say(3)); r = r * 100 + (int) __builtin_expect(c * 10, set(&c, 6)); return r * 10 + c; }
int nested(void) { return three(say(three(say(1), say(2), 0)), say(4), say(5)); }
