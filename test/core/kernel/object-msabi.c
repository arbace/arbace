/* K3 (doc/core/SPEC.md §15.50): functions of GNU's ms_abi, the convention UEFI's services are called by: a table of pointers, calls with
   arguments in registers and on the stack, numbers and structures, functions of this unit given out, a typedef, a cast, a variadic one,
   beside functions of the unit's own convention; and three functions whose attributes change nothing here. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-msabi.main.c, whose assembly takes and gives the registers by their names. Arbace's own, EPL-1.0. */
/* c2r-mutant: abi-c */
/* c2r-mutant: abi-loose */
#define MS __attribute__((ms_abi))
typedef unsigned long u64;
struct pair { int lo, hi; };	/* 8 bytes: in one register */
struct odd { char c[3]; };	/* by address */
struct big { u64 a, b, c; };	/* by address, given back through a pointer */
typedef u64 MS visit_t(u64, void *);
struct table {
	u64 (MS *sum)(u64, u64, u64, u64, u64, u64);
	double (MS *mix)(double, int, double, int, double);
	struct pair (MS *swap)(struct pair, struct odd);
	struct big (MS *grow)(struct big, int);
	u64 (MS *each)(visit_t *, void *);
	u64 (*plain)(u64, u64);		/* the unit's own convention */
};
extern int MS gather(int n, ...);
extern u64 own(u64, u64) __attribute__((sysv_abi));

u64 call_sum(struct table *t) { return t->sum(1, 2, 3, 4, 5, 6); }
double call_mix(struct table *t) { return t->mix(1.5, 2, 3.25, 4, 5.0); }
int call_swap(struct table *t)
{
	struct pair p = { 3, 40 };
	struct odd o = { { 1, 2, 5 } };
	p = t->swap(p, o);
	return p.lo * 100 + p.hi;
}
u64 call_grow(struct table *t)
{
	struct big b = { 1, 20, 300 };
	struct big g = t->grow(b, 2);
	return g.a + g.b + g.c + b.a;
}
static u64 MS visit(u64 v, void *total) { *(u64 *)total += v; return *(u64 *)total; }
u64 call_each(struct table *t) { u64 total = 5, last = t->each(visit, &total); return last * 1000 + total; }
extern int MS loose();			/* of no prototype */
int call_loose(int a) { return loose(a, 5); }
u64 call_plain(struct table *t) { return t->plain(9, 4) * 10 + own(2, 1); }
u64 call_cast(void *p) { return ((u64 (MS *)(u64, u64, u64, u64, u64, u64))p)(6, 5, 4, 3, 2, 1); }
int call_gather(void) { return gather(3, 10, 2.5, 7L); }

/* given out: the harness's assembly calls them by the registers' names */
u64 MS entry(u64 a, u64 b) { return own(a, b) * 2 + a; }
visit_t *pick(int which) { return which ? visit : (visit_t *)0; }
u64 MS seven(u64 a, u64 b, u64 c, u64 d, u64 e, double f, struct big g) { return a + 10 * b + 100 * c + 1000 * d + 10000 * e + 100000 * (u64)f + 1000000 * g.c; }

/* no register parameters to count and none to clear on x86-64; more instructions allowed */
__attribute__((regparm(3))) int packed3(int a) { return a + 3; }
__attribute__((target("avx2,bmi"))) int more(int a) { return a + 4; }
__attribute__((zero_call_used_regs("skip"))) int plainly(int a) { return a + 5; }
