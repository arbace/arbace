/* The stack pointer by a register variable of the whole file, for aarch64 (doc/core/SPEC.md §15.70). A statement with an operand that stands
   at the stack pointer says it reads memory: gcc may make one of two such statements side by side, never across a call, a barrier or an
   atomic access. Here a clock hand is read by an instruction gcc is told nothing of, and moved by the harness, by a store in another
   statement, by an atomic access: a reading kept from before shows an older hour. And the pointer's value as a number. Arbace's own, EPL-1.0. */
/* c2r-text: options(nostack) */
/* c2r-text: [sp] */
/* c2r-text: mov {}, sp */
/* c2r-no-text: options(pure, nomem, nostack)) */
/* c2r-mutant: asm-top-pure */
/* c2r-mutant: asm-sp */
register const signed char *pile asm("sp");
int hand = 1;
extern void move(int by);

/* no text names the operand; the hour is read behind the compiler's back */
static inline int hour(void)
{
  int h;
  asm("adrp %x[h], hand\n\tldrsw %x[h], [%x[h], #:lo12:hand]" : [h] "=r" (h) : [any] "Q" (*(const short *)pile));
  return h;
}
int over_call(void) { int a = hour(); move(3); return a * 100 + hour(); }
int over_store(int to) { int a = hour(); asm volatile("str %w0, [%1]" :: "r" (to), "r" (&hand) : "memory"); return a * 100 + hour(); }
int over_atomic(int *seen) { int a = hour(); __atomic_fetch_add(seen, 2, __ATOMIC_SEQ_CST); return hour() - a; }
int until(int last) { int n = 0; while (n < 50 && hour() < last) { move(2); n++; } return n; }
int side_by_side(void) { return hour() - hour(); }

/* the text names it: gcc writes the bare register, whatever the type */
int peeked(int v) { int r; asm("ldr wzr, %[top]\n\tadd %w[r], %w[v], #7" : [r] "=r" (r) : [v] "r" (v), [top] "Q" (*(int *)(void *)pile)); return r; }
int peeked_wide(int v) { int r; asm("sub %w0, %w1, #7\n\tldr xzr, %2" : "=&r" (r) : "r" (v), "m" (*(const volatile unsigned long *)(unsigned long)pile)); return r; }

/* the value: a number, an address compared with a local's, the same after a call */
unsigned long low_bits(void) { return (unsigned long)pile & 15; }
int below(void) { signed char here[24]; move(0); asm volatile("" :: "r" (here) : "memory"); return here >= pile && here - pile < 4096; }
int kept(void) { const signed char *a = pile; move(0); return a == pile; }
