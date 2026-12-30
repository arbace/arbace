/* A statement the C shim holds alone, written by a macro of the unit's own file: the shim's copy stands at the file's end with names of its own, so it is
   printed from the expansion, never as the invocation (doc/core/SPEC.md §15.18). The macros are redefined after their use.
   Judged against gcc's object of this file, linked with object-asm-macro.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: c2r_stmt_ */
/* c2r-mutant: macro-text */
#define THROUGH(from, to) __asm__("movd %1, %%xmm0\n\tmovd %%xmm0, %0" : "=m"(to) : "m"(from) : "xmm0")
#define STEP 5
#define TEXT "movd %0, %%xmm1\n\taddl %1, %0"
#define ADD(x) __asm__(TEXT : "+r"(x) : "ri"(STEP) : "xmm1", "cc")

static int calls;
static void note(void) { calls++; }
int noted(void) { return calls; }

/* an argument's name in the invocation, a pointer's, a member's */
void copy(const int *p, int *q) { note(); THROUGH(*p, *q); note(); }
struct pair { int a, b; };
void swap_in(struct pair *s, int v) { note(); THROUGH(v, s->b); note(); }

/* macros in the operands and as the template */
int add(int v) { note(); ADD(v); return v; }

/* a type by a macro */
#define WORD int
int whole(int v) { WORD w = v; note(); ADD(w); return w; }
#undef WORD
#define WORD short
WORD half(WORD a) { return a; }

#undef THROUGH
#define THROUGH(from, to) __asm__("movl $0, %0" : "=m"(to) : "m"(from))
#undef STEP
#define STEP 7
#undef TEXT
#define TEXT "subl %1, %0"
int step(void) { return STEP; }
