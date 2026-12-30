/* A function that a header gave an inline body of GNU's gnu_inline first and the file defines then: gcc 15.2 inlines neither body at any call, so of what it gives back a caller knows what the declarations say, its alloc_size or nothing, and never what
   the file's body does (doc/core/SPEC.md §15.83). A boat's rope store, written from that idea alone; judged with object-twin-apart.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-gcc-object */
/* c2r-mutant: inline-apart */
typedef unsigned long size;
#define FIRST extern inline __attribute__((__always_inline__, __gnu_inline__))
#define ROOM(p) (long)__builtin_dynamic_object_size(p, 0)
void *spin(size yards) __attribute__((__alloc_size__(1)));

void *rope(size yards) __attribute__((__alloc_size__(1)));
FIRST void *rope(size yards) { return spin(yards); }
void *rope(size yards) { return spin(yards * 3 + 5); } /* (and a splice at each end) */
long rope_of_eight(void) { return ROOM(rope(8)) + 100 * (rope(8) != 0); }
long rope_kept(size n) { char *r = rope(n), *s = rope(20); return ROOM(r) * 1000 + ROOM(s); }

FIRST void *net(size knots) { return spin(knots); }
void *net(size knots) { return spin(knots * 4); }
long net_kept(void) { char *n = net(6); return ROOM(n); }

/* one that no header had first is read by its body */
void *sail(size n) { return spin(n + 7); }
long sail_kept(void) { char *s = sail(6); return ROOM(s); }

FIRST long knot(long n) { return n + 1; }
long knot(long n) { return n * 2; }
long knots(void) { return knot(5) * 10 + __builtin_constant_p(knot(5)); }
