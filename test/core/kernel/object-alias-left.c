/* Functions left to the C shim (C2R_LEAVE=1, doc/core/SPEC.md §15.38) that have a second name, name one, or have an attribute c2r has no
   Rust for (§15.50, §15.52, §15.53): an alias is made once, where its target stands. Judged against gcc's object of this file: its symbols
   and the harness's run (object-alias-left.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-refused: its attribute zero_call_used_regs */
/* c2r-printed: plain far_rust pick use look put ends */
/* c2r-mutant: shim-alias */
/* c2r-mutant: alias-nowhere */
#define A(...) __attribute__((__VA_ARGS__))
#define HERE ((unsigned long)__builtin_frame_address(1) != 0x1d1)

/* left to the C, external and internal, each with a second name, the last a name of a name */
int outer(int a) { return a * 2 + HERE; }
extern int outer_too(int) A(alias("outer"));
static A(noinline) int inner(int a) { return a * 3 + HERE; }
extern int inner_too(int) A(alias("inner"));
extern int inner_three(int) A(weak, alias("inner_too"));

/* printed in Rust, called by the C by its second name alone */
static A(noinline) int plain(int a) { return a - 1; }
extern int plain_too(int) A(alias("plain"));

/* an object the C names by its own name and by the other: the C's; one it names by the second alone: the Rust's */
static int both = 5;
extern int both_too A(alias("both"));
static int mine = 7;
extern int mine_too A(alias("mine"));
static const int fixed[3] = { 11, 12, 13 };
extern const int fixed_too[3] A(alias("fixed"));

int stir(int a)
{
	int was;
	both = a;
	both_too += 1;		/* the same object: was is a + 1 */
	was = both;
	mine_too += was;
	return was * 100 + fixed_too[a & 1] + plain_too(a) + HERE;
}

/* an attribute gcc alone knows, its function called from the Rust */
A(noinline, zero_call_used_regs("used-gpr")) int wiped(int a) { return a ^ 0x33; }

/* another convention, on both sides of the border */
static A(noinline, ms_abi) long far_c(long a, long b, long c, long d, long e) { return a + 10 * b + 100 * c + 1000 * d + 10000 * e + HERE; }
A(noinline, ms_abi) long far_rust(long a, long b, long c, long d, long e) { return e + 10 * d + 100 * c + 1000 * b + 10000 * a; }
typedef long (A(ms_abi) *far_t)(long, long, long, long, long);
long cross(long a) { return far_rust(a, 2, 3, 4, 5) + HERE; }
far_t pick(int i) { return i ? far_c : far_rust; }

/* printed in Rust: each by its names */
int use(int a) { return outer(a) * 10000 + outer_too(a) * 100 + inner(a) + inner_too(a) + inner_three(a) + wiped(a); }
int look(void) { return both * 10000 + both_too * 100 + mine + mine_too; }
void put(int a) { both_too = a; mine = a + 1; }
int *ends(int i) { return i ? &both : &both_too; }
