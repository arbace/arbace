// The harness of object-retaddr-room.c: its own code is compiled without the options, and it gives the thunk they name. Each function is
// called through `sail`, which has a word of its own in every register that a call may change, or an argument, and keeps what they hold
// after. Of those it says only whether one is an address of the stack: which registers a compiler uses is its own affair.
#include <stdio.h>
#include <string.h>

struct load { long cars, people; };
struct post { const char *name; void *(*asks)(int open); };
extern const struct post posts[2];
void *captain_asks(int open);
void *st(int open);
void *cook_asks(int open);
void *pilot_asks(int open);
void *bell_rung(int times, ...);
long deck_one(long cars);
long deck_two(long cars, long vans);
long deck_three(long cars, long vans, long bikes);
long deck_seven(long a, long b, long c, long d, long e, long f, long g);
long mast_three(long low, long mid, long high);
long mast_seven(long low, long b, long c, long d, long e, long f, long high);
struct load both_decks(long cars, long people);
long hold_filled(int n);

void *called_from;
long aboard;
void stowed(long *row, int n)
{
	for (int i = 0; i < n; i++)
		row[i] = i * 10L + 1;
}

/* the function, its arguments, its result's two registers, and rcx, rdx, rsi, rdi, r8, r9, r10, r11 after it */
struct trip { const void *to; long arg[7]; long result[2]; long after[8]; };
void sail(struct trip *t);
extern char sail_back[];
__asm__(".pushsection .text\n.globl __x86_return_thunk\n.type __x86_return_thunk, @function\n"
	"__x86_return_thunk:\n\tret\n.size __x86_return_thunk, . - __x86_return_thunk\n"
	".globl sail, sail_back\n.type sail, @function\nsail:\n"
	"\tpush %rbx\n\tpush %rbp\n\tmov %rdi, %rbx\n"
	"\tpush 56(%rbx)\n"
	"\tmov 8(%rbx), %rdi\n\tmov 16(%rbx), %rsi\n\tmov 24(%rbx), %rdx\n\tmov 32(%rbx), %rcx\n\tmov 40(%rbx), %r8\n\tmov 48(%rbx), %r9\n"
	"\tmov $0x5a5a5a, %r10d\n\tmov $0x5a5a5b, %r11d\n\txor %eax, %eax\n"
	"\tcall *(%rbx)\nsail_back:\n"
	"\tmov %rax, 64(%rbx)\n\tmov %rdx, 72(%rbx)\n"
	"\tmov %rcx, 80(%rbx)\n\tmov %rdx, 88(%rbx)\n\tmov %rsi, 96(%rbx)\n\tmov %rdi, 104(%rbx)\n"
	"\tmov %r8, 112(%rbx)\n\tmov %r9, 120(%rbx)\n\tmov %r10, 128(%rbx)\n\tmov %r11, 136(%rbx)\n"
	"\tadd $8, %rsp\n\tpop %rbp\n\tpop %rbx\n\tret\n.size sail, . - sail\n.popsection\n");

static const char *const names[8] = { "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11" };

/* the rows that say where such bytes begin, one for each function that has them: the linker names the section's ends */
extern const char *const __start___patchable_function_entries[], *const __stop___patchable_function_entries[];

static void entry(const char *what, const void *f)
{
	int rows = 0;
	unsigned char room[16];
	int nops = 0;

	memcpy(room, (const char *)f - 16, 16);
	for (int i = 0; i < 16; i++)
		nops += room[i] == 0x90;
	for (const char *const *r = __start___patchable_function_entries; r < __stop___patchable_function_entries; r++)
		rows += *r == (const char *)f - 16;
	printf("%s: room %s, rows %d, entry %s\n", what, nops == 16 ? "yes" : "no", rows, (unsigned long)f % 16 ? "elsewhere" : "at 16");
}

/* the registers that lead to the stack after the call */
static void left(const struct trip *t)
{
	long here = (long)&here;

	for (int i = 0; i < 8; i++) {
		long far = t->after[i] - here;

		printf(" %s %s", names[i], far > -0x10000 && far < 0x10000 ? "yes" : "no");
	}
	printf("\n");
}

static struct trip sailed(const void *to, int args, int two)
{
	struct trip t = { to, { 0 }, { 0 }, { 0 } };

	for (int i = 0; i < 7; i++)
		t.arg[i] = i < args ? 3 + 2 * i : 0x5a5a00 + i;
	called_from = 0;
	sail(&t);
	if (!two)
		t.result[1] = 0;
	return t;
}

static void deck(const char *what, const void *to, int args, int two)
{
	struct trip t = sailed(to, args, two);

	printf("%s: %ld %ld, called from %s;", what, t.result[0], t.result[1], called_from == sail_back ? "sail" : "elsewhere");
	left(&t);
}

static void mast(const char *what, const void *to, int args)
{
	struct trip t = sailed(to, args, 0);

	printf("%s: %ld;", what, t.result[0]);
	left(&t);
}

static void asked(const char *what, const void *to)
{
	struct trip t = sailed(to, 1, 0);

	printf("%s: %s, aboard %ld\n", what, t.result[0] == (long)sail_back ? "sail" : "elsewhere", aboard);
}

int main(void)
{
	struct trip bell = { bell_rung, { 6, 1, 20, 300, 4000, 50000, 600000 }, { 0 }, { 0 } };

	entry("captain", captain_asks);
	entry("mate", posts[1].asks);
	entry("pilot", pilot_asks);
	entry("st", st);
	entry("cook", cook_asks);
	entry("bell", bell_rung);
	entry("one", deck_one);
	entry("two", deck_two);
	entry("three", deck_three);
	entry("seven", deck_seven);
	entry("both", both_decks);
	entry("mast of three", mast_three);
	entry("mast of seven", mast_seven);
	for (int i = 0; i < 2; i++)
		asked(posts[i].name, posts[i].asks);
	asked("pilot", pilot_asks);
	asked("st", st);
	asked("cook", cook_asks);
	printf("nobody: %d\n", captain_asks(0) == 0);
	sail(&bell);
	printf("bell: %s, aboard %ld\n", bell.result[0] == (long)sail_back ? "sail" : "elsewhere", aboard);
	deck("one", deck_one, 1, 0);
	deck("two", deck_two, 2, 0);
	deck("three", deck_three, 3, 0);
	deck("seven", deck_seven, 7, 0);
	deck("both", both_decks, 2, 1);
	mast("mast of three", mast_three, 3);
	mast("mast of seven", mast_seven, 7);
	printf("hold: %ld %ld\n", hold_filled(1), hold_filled(9));
	return 0;
}
