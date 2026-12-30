/* The address of what lies inside a union's member (doc/core/SPEC.md §15.3): Rust takes the address of the member itself without `unsafe`, and
   of a member, or an element, of that member within it alone. c2r printed both without, in a local's initializer and at an operand in memory of
   an asm statement, and rustc refused the unit. A parcel's label, read as one number or by its parts. Judged by core-kernel c2r-objects-judge
   against gcc's object of this file, linked with object-union-inner.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: union-inner */
struct pair { unsigned int left, right; };
union label { unsigned long whole; struct pair p; struct { struct pair q; unsigned int more; } deep; struct { unsigned int lo, hi; }; };

unsigned long member(unsigned long v) { union label u = { v }; unsigned long *w = &u.whole; *w += 1; return u.whole; }
unsigned long inner(unsigned long v) { union label u = { v }; unsigned int *w = &u.p.right; *w += 2; return u.whole; }
unsigned long deeper(unsigned long v) { union label u = { v }; unsigned int *w = &u.deep.q.left; *w += 3; return u.whole; }
unsigned long nameless(unsigned long v) { union label u = { v }; unsigned int *w = &u.hi; *w += 4; return u.whole; }
unsigned long through(union label *u) { unsigned int *w = &u->p.left; *w += 5; return u->whole; }
unsigned long operand(unsigned long v)
{
	union label u = { v };
	asm("addl $6, %0" : "+m" (u.p.right) : : "cc");
	asm("addl $7, %0" : "+r" (u.lo) : : "cc");
	return u.whole;
}
