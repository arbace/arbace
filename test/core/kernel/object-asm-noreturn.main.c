/* The harness of object-asm-noreturn.c: what each firing gives, or the cone and the word it stands still with, read from the registers where
   it stopped. A cone of ten or more ends the firing, a smaller one lets it go on. It should print:
   glaze: 0 0 0 [cone 14, the glaze runs] [cone 14, the glaze runs]
   turns: [cone 3, turn the pots]-24 0 [cone 3, turn the pots]4 28 [cone 3, turn the pots]32 56 [cone 3, turn the pots]60 124
   draught: [no draught, 1] 6 12 18 [no draught, 41] 2 8 14 [no draught, 81] -2
   coals: 71 142 [cone 17, ash up to the grate] 284
   coals: 981 1052 1120 1191 1262 1330 1401 1472 [cone 19, the grate bends] 1611 1682 [cone 19, the grate bends] 1821
   door: 0 1 [cone 23, the door is open] 9 -2 25 36 49 64 1600 100
   38 fires, vents: yes, others: 0
   Arbace's own, EPL-1.0. */
#define _GNU_SOURCE
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <ucontext.h>
int glaze(int), turns(int), draught(int), coals(int), door(int);
extern const int __start_vents[], __stop_vents[];
static int fires;
int heat(int shelves) { fires++; return shelves * 7 + (shelves > 5 ? 20 : 0); }
static sigjmp_buf outside;
static void stands(int sig, siginfo_t *info, void *at)
{
	greg_t *r = ((ucontext_t *)at)->uc_mcontext.gregs;
	(void)info;
	if (sig == SIGSEGV) printf("[no draught, %d]", (int)r[REG_RDI]);
	else printf("[cone %d, %s]", (int)r[REG_RAX], (const char *)r[REG_RDX]);
	if (sig == SIGSEGV || r[REG_RAX] >= 10) siglongjmp(outside, 1);
}
static void fire(const char *name, int (*kiln)(int), int from, int to)
{
	printf("%s:", name);
	for (volatile int n = from; n <= to; n++) {
		printf(" ");
		if (!sigsetjmp(outside, 1)) printf("%d", kiln(n));
	}
	printf("\n");
}
int main(void)
{
	struct sigaction a = { 0 };
	a.sa_sigaction = stands;
	a.sa_flags = SA_SIGINFO;
	sigaction(SIGTRAP, &a, 0);
	sigaction(SIGSEGV, &a, 0);
	fire("glaze", glaze, 3, 7);
	fire("turns", turns, -1, 6);
	fire("draught", draught, 0, 9);
	fire("coals", coals, 1, 4);
	fire("coals", coals, 11, 23);
	fire("door", door, 0, 10);
	/* gcc may copy a statement: that a vent is written down, and none of another number */
	int vents = 0, others = 0;
	for (const int *v = __start_vents; v < __stop_vents; v++) vents++, others += *v != 5207;
	printf("%d fires, vents: %s, others: %d\n", fires, vents ? "yes" : "none", others);
	return 0;
}
