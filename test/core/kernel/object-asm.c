/* K3-S7 (doc/core/SPEC.md §15.19): inline assembly as a kernel's object holds it: GNU's global register variable of the stack
   pointer, an output of a statement whose function the C shim holds whole (bits) and of one outlined (locked: it calls the
   unit's own function); an operand that is an expression, the shim's to evaluate; file-scope assertions, one naming a
   function nothing calls, one an object that could not be the shim's; a call gcc must prove dead (of a function
   with attribute error) beside a statement; an operand declared by typeof of another; a macro's local within its own expansion; a
   statement expression ending in another; GNU's __typeof_unqual__ before C23; a
   count by its operand's size, its other cases dead. Judged against gcc's object of this file, linked with object-asm.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-text: c2r_stmt_ */
/* c2r-text: _bits(v) */
/* c2r-no-text: _ones_in_0( */
/* c2r-mutant: shim-no-regvar */
/* c2r-mutant: asm-expr-names */
/* c2r-mutant: asm-expr-args */
/* c2r-mutant: assert-fn */
/* c2r-mutant: shim-error-callee */
/* c2r-mutant: asm-typeof */
/* c2r-mutant: asm-scope */
/* c2r-mutant: nested-stmt-expr */
/* c2r-mutant: shim-std */
/* c2r-mutant: switch-dead */
register unsigned long stack_now asm("rsp");
#define FRAME "+r" (stack_now)

static int never(int v) { return v + 1; }
_Static_assert(__builtin_types_compatible_p(__typeof__(never(1)), int), "never's type");

static inline int bits(unsigned v) {
  int n;
  asm("popcntl %[v], %[n]" : [n] "=r" (n), FRAME : [v] "r" (v) : "cc");
  return n;
}
int bits_of(unsigned v) { return bits(v); }

struct cell { long pad; int count; };
static int calls;
static void note(void) { calls++; }
/* only an assertion asks about it; its initializer names an object, so the shim could not own it */
static int *const watched[] = { &calls, 0, 0 };
_Static_assert(sizeof watched == 3 * sizeof(__typeof__(watched[0])), "three places are watched");

int locked(struct cell *c, int by, int over) {
  int old = by;
  note();
  asm("lock; xaddl %0, %1" : "+r" (old), "+m" (c->count), FRAME : : "memory", "cc");
  note();
  asm("subl %2, %0" : "=r" (old) : "0" ((int)(old - by * 7)), "r" (over * 2) : "cc");
  return old * 100 + calls;
}

/* a turn over the word's width is refused where the count is known: dead by the caller's constants alone, so a wrapper of the
   function, to which they are none, would keep the call */
extern void too_far(void) __attribute__((__error__("a turn over the word's width")));
static inline __attribute__((__always_inline__)) unsigned turned(unsigned v, int by, int known) {
  if (known && by > 31) too_far();
  asm("roll %%cl, %0" : "+r" (v) : "c" (by) : "cc");
  return v;
}
unsigned turn_five(unsigned v) { return turned(v, 5, __builtin_constant_p(5)); }
unsigned turn(unsigned v, int by) { return turned(v, by, __builtin_constant_p(by)); }

/* an operand declared by the type of another: a count rounded up in place, to a power of two */
int round_up(struct cell *c, int to) {
  __typeof__(c->count) low = to - 1;
  note();
  asm("addl %1, %0; notl %1; andl %1, %0" : "+m" (c->count), "+r" (low) : : "cc");
  return c->count;
}

#define ADDED(p, v) ({ __typeof__(p) at_ = (p); int old_ = (v); asm("xaddl %0, %1" : "+r" (old_), "+m" (*at_) : : "cc"); old_; })
int added_twice(struct cell *c, int v) { note(); return ADDED(&c->count, ADDED(&c->count, v) + 1); }

/* a statement expression whose value is another one's, of a type without its qualifiers */
#define NEGATED(at) ({ long wide_ = *(at) - 1L; ({ __typeof_unqual__(*(at)) less_ = wide_; asm("notl %0" : "+r" (less_)); less_; }); })
int negated(const volatile struct cell *c) { note(); return NEGATED(&c->count); }
static inline int hi(const volatile int *p) { __typeof_unqual__(*p) v = *p; asm("bswap %0" : "+r" (v)); return v; }
int top(struct cell *c) { return hi(&c->count); }

/* the ones of a value, by the instruction of its size: one case lives, the other's operands have no such size */
#define ONES(x) ({ __typeof__(x) of_ = (x); long ones_; \
    switch (sizeof of_ * 8) { \
    case 64: asm("popcntq %1, %0" : "=r" (ones_) : "r" (of_) : "cc"); break; \
    case 32: asm("popcntl %1, %k0" : "=r" (ones_) : "r" (of_) : "cc"); break; \
    default: ones_ = -1; } \
    ones_; })
int ones_in(struct cell *c) { note(); return ONES(c->count) * 100 + ONES(c->pad); }
