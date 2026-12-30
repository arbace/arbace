/* A function c2r refuses, left to the C shim (C2R_LEAVE=1, doc/core/SPEC.md §15.38): it calls functions printed in Rust and is called by
   them, shares objects with them, internal and external, and has its address taken and compared on both sides. Judged against gcc's object
   of this file: its symbols and the harness's run (object-leave.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-mutant: shim-static-dup */
/* c2r-mutant: left-wrapper */
/* c2r-mutant: left-inline */

/* what c2r has no form of: the address of the caller's frame, level 1; 0 always */
#define FRAME ((unsigned long)__builtin_frame_address(1) == 0x1d1)

/* one object each, read and written by both sides */
static int calls;
static int low, high;
static unsigned char seen[4] = { 1, 2, 3, 4 };
int shared = 5;

static int scale(int a);
static int below(int a);
typedef int (*step_t)(int);
/* internal, its initializer names functions: the Rust's, by a symbol of c2r's */
static struct { step_t step; int *count; } table[2] = { { scale, &calls }, { below, &low } };

/* internal, printed; the refused function calls it and takes its address */
static __attribute__((__noinline__)) int scale(int a) { calls += 1; return a * 3; }
/* external, printed, declared by its definition alone */
int offset(int a) { high += a; return a + shared; }
/* inline: the C copies it, as gcc does */
static inline __attribute__((__always_inline__)) int mix(int a) { low += 2; return a ^ 0x55; }

/* internal, printed, called by the C alone: its return address is in its caller */
static __attribute__((__noinline__)) void *whence(void) { calls += 1; return __builtin_return_address(0); }

/* refused (the frame's caller's address), external */
int above(int a)
{
	static int own = 40;
	int f = FRAME;
	step_t s = a & 1 ? scale : offset;
	calls += 100; own += 1; shared += 1; seen[a & 3] += 7;
	return s(a) + mix(a) + offset(a) + table[0].step(a) + *table[1].count + own + f
		+ 100000 * ((unsigned long)whence() - (unsigned long)above < 4096);
}
/* refused, internal: called, and its address in a table and compared */
static int below(int a)
{
	calls += 1000;
	return scale(a) + FRAME + (table[1].step == below);
}
/* refused, internal, of variable arguments */
static __attribute__((__noinline__)) int sum(int n, ...)
{
	__builtin_va_list ap;
	int i, t = FRAME;
	__builtin_va_start(ap, n);
	for (i = 0; i < n; i++) t += __builtin_va_arg(ap, int);
	__builtin_va_end(ap);
	calls += n;
	return t;
}
/* refused, a struct by value in and out, which calls another refused one */
struct pair { int a; long b; };
struct pair swap(struct pair p)
{
	struct pair q = { (int)p.b + sum(2, 3, 4), p.a + FRAME };
	return q;
}

/* the harness's, declared by a type's name, named by its address alone */
extern __typeof__(offset) elsewhere;
/* refused, `extern inline` as gnu_inline means it: no symbol of its own, so the Rust's calls take an entry around it, no alias */
extern inline __attribute__((__always_inline__, __gnu_inline__, __artificial__)) int plain(int a)
{
	return a + 7 + FRAME + ({ (&elsewhere); })(a);
}
int through(int a) { return plain(a) * 2; }
/* refused, inline, with an assertion that asks __builtin_constant_p: decided in its own body, no caller's constant needed */
extern void bad_size(void) __attribute__((__error__("bad size")));
static inline __attribute__((__always_inline__)) int fits(long x)
{
	if (!(sizeof(x) == 8 || __builtin_constant_p(x))) bad_size();
	return (int)x + 3 + FRAME;
}

/* printed */
int use(int a)
{
	struct pair p = { a, 9 };
	p = swap(p);
	return fits(a) + above(a) + below(a) + sum(3, a, a, a) + mix(a) + p.a * 100 + (int)p.b;
}
step_t which(int i) { return table[i & 1].step; }
int same(void) { return (table[1].step == below) + 2 * (which(0) == scale); }
int count(void) { return calls; }
int state(int i) { return low * 10000 + high * 100 + seen[i & 3]; }
