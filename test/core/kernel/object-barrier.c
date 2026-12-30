/* kernel-1226 (doc/core/SPEC.md §15.31): an asm statement of an empty template in an object is a compiler barrier: another CPU, an
   interrupt or a device sees the order of the accesses about it, so rustc, which optimizes, must keep it. Each function's accesses
   through its first argument are counted in gcc's assembly and in rustc's; the same without the statement is the control. A wait on a
   plain word ends only when the barrier in its loop has the word read again (the harness's handler writes it).
   Arbace's own, EPL-1.0. */
/* c2r-many-access: post */
/* c2r-many-access: again */
/* c2r-many-access: held */
/* c2r-one-access: post_plain movl */
/* c2r-one-access: again_plain movl */
/* c2r-mutant: asm-barrier */
#define barrier() __asm__ __volatile__("" : : : "memory")
/* v goes into a register and comes out of it; nobody says that nothing happened there */
#define HIDE(v) __asm__("" : "+r" (v))
int go;
/* two stores, the first seen by whoever looks between them */
void post(int *p) { *p = 1; barrier(); *p = 2; }
void post_plain(int *p) { *p = 1; *p = 2; }
/* two reads */
int again(int *p) { int a = *p; barrier(); return a * 10 + *p; }
int again_plain(int *p) { int a = *p; return a * 10 + *p; }
/* in a statement expression, an input beside the clobber */
int held(int *p) { return ({ int a = *p; asm volatile("" : : "r" (p) : "memory"); a; }) + *p; }
/* a wait: without the barrier the word is read once, and the loop has no end */
int wait_go(void) { int n = 0; while (!go) { n |= 1; barrier(); } go = 0; return n; }
/* a function of nothing else, and a value given back through an empty template */
static inline void pause_here(void) { barrier(); }
int hidden(int v) { pause_here(); HIDE(v); return v + 1; }
