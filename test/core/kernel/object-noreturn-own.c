/* A noreturn function that ends in a call of one of the unit's own: `-> !` too, as of an extern one, wherever the other stands (doc/core/SPEC.md,
   831-D6). Not one that ends in a call of a function whose own end is reached, nor in a `do { } while (0)`, nor two that end in each other:
   without `-> !`, as before.
   Judged against gcc's object of this file (object-noreturn-own.main.c). Arbace's own, EPL-1.0. */
/* c2r-text: fn last(mut a: i32) -> ! */
/* c2r-text: fn over(a: i32) -> ! */
/* c2r-text: fn ways(a: i32, b: i32) -> ! */
/* c2r-no-text: fn once(a: i32) -> ! */
/* c2r-no-text: fn doubtful(a: i32) -> ! */
/* c2r-no-text: fn ping(a: i32) -> ! */
/* c2r-mutant: noreturn-own */
#define NORETURN __attribute__((noreturn))
extern NORETURN void quit(int);
extern int work(int);
NORETURN void last(int a);
NORETURN static __attribute__((noinline)) void maybe(int a);

/* over its callee, which stands below, which stands over its own */
NORETURN void over(int a) { work(a); last(a + 1); }
NORETURN void last(int a) { if (a > 40) a = work(a); quit(a); }
/* each way through it */
NORETURN void ways(int a, int b)
{
	if (a) {
		work(b);
		last(b);
	} else
		over(b * 2);
}
/* a loop of one round is left in Rust's text: none */
NORETURN void once(int a) { do { over(a); } while (0); }
/* the end of this one is reached as far as its text says, and so of the one that ends in it */
NORETURN static void maybe(int a) { if (a) last(a); }
NORETURN void doubtful(int a) { maybe(a | 1); }
NORETURN void pong(int a);
NORETURN void ping(int a) { work(a); pong(a - 1); }
NORETURN void pong(int a) { if (!a) quit(7); ping(a); }
/* one that comes back, and a call in the midst of it */
int comes(int a) { if (a > 5) over(a); return work(a) + 1; }
