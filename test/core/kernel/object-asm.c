/* K3-S7 (doc/core/SPEC.md §15.19): inline assembly as a kernel's object holds it: GNU's global register variable of the stack
   pointer, an output of a statement whose function the C shim holds whole (bits) and of one outlined (locked: it calls the
   unit's own function); an operand that is an expression, the shim's to evaluate; a file-scope assertion naming a function
   nothing calls; a call gcc must prove dead (the kernel's compile-time assertions) beside a statement; an operand declared
   by typeof of another; a macro's local within its own expansion; a
   statement expression ending in another; GNU's __typeof_unqual__ before C23; an
   exchange by its operand's size, its other cases dead. Judged against gcc's object of this file, linked with object-asm.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-text: c2r_stmt_ */
/* c2r-text: _bits(v) */
/* c2r-no-text: _swap_in_0( */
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

int locked(struct cell *c, int by, int over) {
  int old = by;
  note();
  asm("lock; xaddl %0, %1" : "+r" (old), "+m" (c->count), FRAME : : "memory", "cc");
  note();
  asm("subl %2, %0" : "=r" (old) : "0" ((int)(old - by * 7)), "r" (over * 2) : "cc");
  return old * 100 + calls;
}

/* kmalloc's index: the assertion holds only where a caller's constant folds it away */
extern void size_error(void) __attribute__((__error__("a size of no index")));
static inline __attribute__((__always_inline__)) int size_index(int n, _Bool known) {
  if (n <= 8) return 3;
  if (n <= 16) return 4;
  if (known) size_error();
  else asm("ud2");
  return -1;
}
int size_class(int n) {
  if (__builtin_constant_p(n)) return size_index(n, 1);
  return n / 8;
}
/* and called where it runs: a wrapper of it, whose `known` is no constant, would keep the assertion */
int size_small(int n) { return size_index(n, 0); }

/* an exchange as the kernel writes it: the old value declared by typeof */
int take(struct cell *c, int v) {
  int *at = &c->count;
  __typeof__(*(at)) old = (v);
  note();
  asm("xchgl %0, %1" : "+r" (old), "+m" (*at) : : "memory");
  return old;
}

#define ADDED(p, v) ({ __typeof__(p) at_ = (p); int old_ = (v); asm("xaddl %0, %1" : "+r" (old_), "+m" (*at_) : : "cc"); old_; })
int added_twice(struct cell *c, int v) { note(); return ADDED(&c->count, ADDED(&c->count, v) + 1); }

#define FETCH(p) ({ __typeof__(p) from_ = (p); ({ __typeof_unqual__(*(p)) got_ = (0); asm("movl %1, %0" : "=r" (got_) : "m" (*from_)); got_; }); })
int fetch(struct cell *c) { note(); return FETCH(&c->count); }
static inline int hi(const volatile int *p) { __typeof_unqual__(*p) v = *p; asm("bswap %0" : "+r" (v)); return v; }
int top(struct cell *c) { return hi(&c->count); }

extern void no_such_size(void);
#define XCHG(p, v) ({ __typeof__(*(p)) old_ = (v); \
    switch (sizeof(*(p))) { \
    case 1: { char b_ = old_; asm volatile("xchgb %b0, %1" : "+q" (b_), "+m" (*(p)) : : "memory"); break; } \
    case 2: asm volatile("xchgw %0, %1" : "+r" (old_), "+m" (*(p)) : : "memory"); break; \
    case 4: asm volatile("xchgl %0, %1" : "+r" (old_), "+m" (*(p)) : : "memory"); break; \
    default: no_such_size(); } old_; })
int swap_in(struct cell *c, int v) { note(); return XCHG(&c->count, v); }
