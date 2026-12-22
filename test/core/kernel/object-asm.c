/* K3-S7 (doc/core/SPEC.md §15.19): inline assembly as a kernel's object holds it: GNU's global register variable of the stack
   pointer, an output of a statement whose function the C shim holds whole (bits) and of one outlined (locked: it calls the
   unit's own function); an operand that is an expression, the shim's to evaluate; a file-scope assertion naming a function
   nothing calls. Judged against gcc's object of this file, linked with object-asm.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-text: c2r_stmt_ */
/* c2r-text: c2r_asm_ */
/* c2r-mutant: shim-no-regvar */
/* c2r-mutant: asm-expr-names */
/* c2r-mutant: asm-expr-args */
/* c2r-mutant: assert-fn */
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

int locked(struct cell *c, int by, int over) {
  int old = by;
  note();
  asm("lock; xaddl %0, %1" : "+r" (old), "+m" (c->count), FRAME : : "memory", "cc");
  note();
  asm("subl %2, %0" : "=r" (old) : "0" ((int)(old - by * 7)), "r" (over * 2) : "cc");
  return old * 100 + calls;
}
