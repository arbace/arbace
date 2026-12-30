/* Functions whose `unsafe` blocks hold their own answer, printed `fn` (doc/core/SPEC.md §15.87): a machine statement of no instruction, one that is
   its operands' values and no more, the address of a part of a static; and beside each one that needs its caller's word, `unsafe fn`. Judged against
   gcc's object of this file, linked with object-plain-fn.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: pub extern "C" fn grown( */
/* c2r-text: pub extern "C" fn settled( */
/* c2r-text: pub extern "C" fn crossed( */
/* c2r-text: pub extern "C" fn place( */
/* c2r-text: pub extern "C" fn through( */
/* c2r-text: extern "C" fn twice( */
/* c2r-no-text: unsafe extern "C" fn twice( */
/* c2r-text: pub unsafe extern "C" fn follows( */
/* c2r-text: pub unsafe extern "C" fn counts( */
/* c2r-text: pub unsafe extern "C" fn at_count( */
/* c2r-text: pub unsafe extern "C" fn carried( */
/* c2r-text: pub unsafe extern "C" fn stated( */
/* c2r-text: pub unsafe extern "C" fn loads( */
/* c2r-text: pub unsafe extern "C" fn asks( */
/* c2r-text: pub unsafe extern "C" fn by_call( */
/* c2r-mutant: plain-any */
/* c2r-mutant: plain-none */
/* c2r-mutant: plain-volatile */
/* c2r-mutant: plain-index */
extern int given(int);
int table[8] = { 3, 1, 4, 1, 5, 9, 2, 6 };
int count;
/* registers in, a register out, and the C says no more of it */
static inline int threefold(unsigned x) { int r; asm("leal 1(%1,%1,2),%0" : "=r" (r) : "r" (x)); return r; }
int grown(unsigned x) { return threefold(x | 1) + 1; }
/* two that hold no instruction: one that says a local may have changed where it lies, and then all of memory, and one whose operands change places */
int settled(int x) { int cup = x + 2; asm volatile("" : "+m" (cup)); cup ^= 1; asm volatile("" : : : "memory"); return cup; }
long crossed(long left, long right) { asm("" : "=r" (left), "=r" (right) : "0" (right), "1" (left)); return left * 10 - right; }
int *place(unsigned i) { return &table[i & 7]; }
int through(int x) { return grown(x) + settled(x); }
/* only its address is taken */
static int twice(int x) { return grown(x) * 2; }
int (*chosen)(int) = twice;
/* a pointer followed; a static's value, an index too; the machine's state, and what C calls volatile; memory behind an operand; a function of C's; one that calls such a one */
int follows(const int *p) { return *p; }
int counts(void) { return ++count; }
int *at_count(void) { return &table[count & 7]; }
int carried(void) { int c; asm volatile("stc; sbbl %0,%0" : "=r" (c) : : "cc"); return c * 6; }
int stated(int x) { int r; asm volatile("movl %1,%0" : "=r" (r) : "r" (x)); return r; }
int loads(const int *p) { int r; asm("movl (%1),%0" : "=r" (r) : "r" (p)); return r; }
int asks(int x) { return given(x); }
int by_call(const int *p, int x) { return follows(p) + grown(x); }
