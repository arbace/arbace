/* An arm that cannot run is not printed (doc/core/SPEC.md §15.55), so nothing in it is refused, nor is a function it alone calls
   asked of the linker: of `if`, `?:`, `&&`, `||`, a switch and a loop on a constant, __builtin_constant_p's answer in the text among them. An arm that
   a label is jumped to in stays. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-arms.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-text: nowhere */
/* c2r-text: static c2r_static_kept__first: i32 = 7; */
/* c2r-text: static c2r_static_kept__second: i32 = 8; */
/* c2r-mutant: settle */
/* c2r-mutant: settle-kept */
/* c2r-no-text: kept__third */
/* c2r-mutant: settle-narrow */
/* c2r-mutant: settle-retain */
/* c2r-mutant: expect-drop */
/* c2r-mutant: cp-imm */
#define ALWAYS static inline __attribute__((__always_inline__))
int nowhere(int);
int seen(int);

/* an immediate the constant arm needs, and a register's the other; the two arms give one number, as which of them runs is the compiler's to say */
ALWAYS long add_known(const long n, long x) { __asm__("addq %1, %0" : "+r"(x) : "i"((n & 63) << 1) : "cc"); return x; }
ALWAYS long add_any(long n, long x) { __asm__("addq %1, %0" : "+r"(x) : "r"((n & 63) << 1) : "cc"); return x; }
ALWAYS long add(long n, long x) { return x - 3 * (n > 40 ? 2 : __builtin_constant_p(n + 1) ? add_known(n, 1) - 1 : add_any(n, x) - x); }
long added(long n, long x) { return add(n, x) + 1000 * add(5, x); }
/* as statements, the constant's answer asked twice: one answer */
long twice(long n) { long r = 1; if (__builtin_constant_p(n)) r = add_known(n, r); else r = add_any(n, r); if (!__builtin_constant_p(n)) r += 100; return r; }

/* an index below 0 where the number is */
#define MODE -1
static const char *const modes[] = { "one", "two" };
const char *mode(void) { return MODE >= 0 ? modes[MODE] : "none"; }

/* the size chooses */
#define PICK(x) ({ long got; switch (sizeof(x)) { case 1: got = nowhere(1); break; case 2: case 4: got = 4; got += seen(2); break; \
	case 8: got = 8; default: got = nowhere(8) + (x); } got; })
#define SMALL(x) ({ long got = 0; switch (sizeof(x)) { case 1: got = 1; case 2: got += 2; break; default: got = nowhere(9); } got; })
long picked(int i, char c, short s) { return PICK(i) + 10 * SMALL(c) + 100 * SMALL(s); }
long inner(int n) { switch (3) { case 1: switch (n) { case 3: nowhere(1); } return nowhere(2); case 2 ... 4: switch (n) { case 1: return 5; default: break; } return 6; } return 7; }

/* the rest: operands past the one that decides, loops never entered, what stands before them kept */
int operands(int a) { return (0 && nowhere(a)) + 2 * (1 || nowhere(a)) + 4 * (seen(a) && 0 && nowhere(a)) + 8 * (a > 1 || 1 || nowhere(a)); }
int loops(int a) { int i = 0; while (0) nowhere(a); for (i = seen(a); 0; nowhere(i)) nowhere(a); do { i += 1; } while (0); return i; }
int first(int a) { if (sizeof(long) == 8) return a + 1; else return nowhere(a); }
/* a condition that does something is done */
int done(int a) { if (seen(a) && 0) return 1; return ({ seen(a + 1); 0; }) ? 2 : 3; }
/* jumped into: it stays */
int entered(int a) { int r = 0; if (a > 2) goto in; if (0) { r = 50; in: r += a; } if (0) { again: r += 7; } if (r < 9) { if (a > 5) goto again; } return r; }
/* its own label alone: gone */
int left(int a) { if (0) { back: a = nowhere(a); if (a) goto back; } return a; }
/* a static gcc keeps whatever runs (`used`, not `retain` alone): the arm or case that holds it stays */
int kept(int a)
{
	if (0) { static const int first __attribute__((__used__)) = 7; }
	if (0) { static const int third __attribute__((__retain__)) = 9; }
	switch (2) { case 1: { static const int second __attribute__((__used__)) = 8; } break; case 2: a++; }
	return a;
}
/* what the other operand of __builtin_expect does is dropped with a first one that is constant, done with one that is not */
int expected(int a) { return __builtin_expect(0, seen(a)) ? nowhere(1) : 2; }
int weighed(int a) { int known = (int) __builtin_expect(sizeof(a) == 4, a++); return known + 10 * (int) __builtin_expect(a == 0, seen(a)); }
/* a switch on a constant compares in its promoted type; a range's ends are converted to it */
int promoted(void) { switch ((unsigned char)200) { case 0 ... 100: return 1; case 150 ... 300: return 2; default: return 3; } }
int beyond(void) { switch ((unsigned char)44) { case 300: return 1; case 44: return 2; default: return 3; } }
int alone(void) { switch ((unsigned char)200) { case 456: return 1; default: return 3; } }
int greatest(void) { switch (4294967294u) { case 0 ... 5: return 1; case -3 ... -1: return 2; default: return 3; } }
