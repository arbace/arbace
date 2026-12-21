/* ci's builder's asm-effects? and empty-asm? (arbace.c.build; 777's M2, queue 767; review 803's M1 and M2): an empty-template
   asm is a barrier only when its outputs have no effect, since gcc evaluates each operand once. Every call expression is an
   effect, whatever its callee's spelling; operands asm-operands cannot parse are one too. An input's effect is evaluated by
   the C line's asm-refs! (the user's ruling, 2026-12-21: "inputs as gcc, outputs refused"). One asm a function, in the order
   judge_test.ae's asm-effects lists them. Arbace's own, EPL-1.0. */
typedef int (*fn_t)(void);
struct s { fn_t fp; };
static int calls, u;
static int next(void) { return ++calls; }
static fn_t fp = next, fa[1] = { next };
static struct s sv = { next }, *sp = &sv;
static void *vp;
static int ia[4];
static fn_t getf(void) { return next; }

void a_ident(void) { asm("" : : "r"(next())); }
void a_deref(void) { asm("" : : "r"((*fp)())); }
void a_index(void) { asm volatile("" : : "r"(fa[0]()) : "memory"); }
void a_dot(void) { asm("" : : "r"(sv.fp())); }
void a_arrow(void) { asm("" : : "r"(sp->fp())); }
void a_cast(void) { asm("" : : "r"(((fn_t) vp)())); }
void a_result(void) { asm("" : : "r"(getf()())); }
void a_stmt(void) { asm("" : : "r"(({ next(); }))); }
void a_pure(void) { asm("" : : "r"(u)); }
void a_cast_kw(void) { asm("" : : "r"((unsigned long)(u))); }
void a_clobber(void) { asm volatile("" : : : "memory"); }
void o_call(void) { asm("" : "+r"(ia[(int) next()])); }
