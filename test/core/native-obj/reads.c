/* What C wants read or written each time is: a word another processor may write between two reads, one a loop waits for, a device's, whose every read counts, a
   local that is volatile. The last look at the instructions knows the frame's slots alone, so nothing here may become one access of two, or none. The other processor
   is played by a store through another pointer to the same word. Our own writing: a lock keeper's gate. */
/* nobj-with: --regs body --peep all */
/* nobj-mutant: peep-any-memory */
/* nobj-mutant: peep-any-memory-found:found */
#define ONCE(x) (*(const volatile __typeof__(x) *) &(x))
#define PUT(x, v) (*(volatile __typeof__(x) *) &(x) = (v))
#ifdef __aarch64__
#define FENCE() __asm__ volatile("dmb ish" : : : "memory")
#else
#define FENCE() __asm__ volatile("mfence" : : : "memory")
#endif
extern long level(long);
/* two reads of one word, the other's store between them */
long twice(long *gate, long *same, long v) { long a = ONCE(*gate); PUT(*same, v); long b = ONCE(*gate); return a * 1000 + b; }
/* two reads and nothing between: a processor may still have written; what the values are is not asked, that both are read the builder's check says */
long glance(long *gate) { long a = ONCE(*gate); long b = ONCE(*gate); return a ^ b; }
/* read for the reading's sake alone */
void touch(long *port) { ONCE(*port); (void) ONCE(port[1]); }
/* a loop that waits, the word written by the other pointer on its way */
long wait(long *gate, long *same, long want) {
  long turns = 0;
  while (ONCE(*gate) != want) { PUT(*same, ONCE(*gate) + 1); if (++turns > 50) return -1; }
  return turns;
}
/* and with a call on its way that writes it */
long watch(long *gate, long want) { long turns = 0; for (long g; (g = ONCE(*gate)) < want; turns += g) level(1); return turns + ONCE(*gate); }
/* a volatile local, written behind its name */
long local(long v) { volatile long mark = v; long *volatile at = (long *) &mark; long a = mark; *at = v + 5; long b = mark; mark = a + b; return mark * 2 + a; }
/* a barrier between two stores, a plain word read before and after */
long passing(long *gate, long *same, long v) { long a = *gate; PUT(*same, v); FENCE(); long b = ONCE(*gate); PUT(*gate, a); return a * 100 + b + ONCE(*same); }
