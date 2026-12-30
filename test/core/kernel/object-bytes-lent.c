/* A block's bytes behind a pointer that a structure of the function's own holds, and behind a block moved on by a number (doc/core/SPEC.md §15.83), as gcc 15.2 has them at -O2. The pointer put into a member of a local structure stays known over calls and an
   asm that overwrites memory while nobody has the structure's address; where the address is given away anywhere in the function, also later, a call between makes it unknown, and an asm that overwrites nothing doesn't. A block of its own size, handed out whole, keeps its bytes for the
   closest part too after a number's step and a further one that the running program makes. A ferry's tickets, written from that idea alone; judged with object-bytes-lent.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-lost: gone_ashore */
/* c2r-mutant: run-part-block */
/* c2r-mutant: run-given-own */
/* c2r-mutant: run-given-own-lent */
typedef unsigned long size;
#define ALL(p) ((long)__builtin_dynamic_object_size(p, 0))
#define PART(p) ((long)__builtin_dynamic_object_size(p, 1))
#define APART __attribute__((__noinline__))
void *pier(size n) __attribute__((__alloc_size__(1)));
void told(int who, long all, long part), whistle(void), board(void *);
struct ticket { long day; char *seat; long fare; };
/* a step of 4 bytes, then the traveller's own */
APART void moved(size n, int k) { char *p = pier(n); p += 4; told(1, ALL(p), PART(p)); p += k & 7; told(2, ALL(p), PART(p)); }
/* kept as a pointer of its own that may be moved on */
APART void strolled(size n, int k) { char *p = pier(n), *stern = p + 3; if (k) stern += k; told(6, ALL(stern), PART(stern)); }
/* nobody else has the ticket: a call between changes nothing */
APART void kept(size n) { struct ticket t = {1, 0, 2}; t.seat = pier(n); whistle(); __asm__ volatile("" : : : "memory"); told(3, ALL(t.seat + 2), t.day + t.fare); }
/* it is lent after the question, and nothing stands between that could write it but an asm that says it doesn't */
APART void lent(size n) { struct ticket t = {1, 0, 2}; t.seat = pier(n); __asm__ volatile("" : : "r"(n)); told(4, ALL(t.seat), t.day); board(&t); }
/* lent, and a call between: gcc knows it no more; c2r says that it lost it */
APART void gone_ashore(size n) { struct ticket t = {1, 0, 2}; board(&t); t.seat = pier(n); whistle(); told(5, ALL(t.seat), t.fare); }
