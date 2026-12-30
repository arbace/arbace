/* Statements that read, change and write an object at once (doc/core/SPEC.md §15.32), one a function: memory read and written, results in a flag and in
   registers of 1, 4 and 8 bytes, fixed registers, rbx among them, and 16 bytes in one go.
   Judged against gcc's object of this file, linked with object-asm-atomic.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: lock cmpxchg16b */
/* c2r-text: sete  */
/* c2r-text: xchgq % */
/* c2r-text: {o1:e} */
/* c2r-no-text: c2r_asm_ */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-cc */
/* c2r-mutant: asm-rbx */
/* c2r-mutant: asm-mem */
struct count { int value; };
struct pair { unsigned long lo, hi; } __attribute__((aligned(16)));

void count_add(int n, struct count *c)
{
	__asm__ __volatile__("lock addl %[n], %[value]" : [value] "+m"(c->value) : [n] "r"(n) : "memory", "cc");
}

void count_inc(struct count *c)
{
	__asm__ __volatile__("lock incl %0" : "+m"(c->value) : : "memory", "cc");
}

_Bool count_down(struct count *c)
{
	_Bool none_left;
	__asm__ __volatile__("lock decl %[value]" : [none] "=@cce"(none_left), [value] "+m"(c->value) : : "memory");
	return none_left;
}

int fetch_add(int n, struct count *c)
{
	__asm__ __volatile__("lock xaddl %1, %0" : "+m"(c->value), "+r"(n) : : "memory", "cc");
	return n;
}

unsigned char fetch_add_byte(unsigned char n, unsigned char *p)
{
	__asm__ __volatile__("lock xaddb %[n], (%[p])" : [n] "+q"(n) : [p] "r"(p) : "memory", "cc");
	return n;
}

unsigned long exchange(unsigned long *p, unsigned long v)
{
	unsigned long was;
	__asm__ __volatile__("lock xchgq %[v], %[at]" : [v] "=r"(was), [at] "+m"(*p) : "0"(v) : "memory");
	return was;
}

/* eax holds what is there, whichever way it went */
_Bool swap_if(int *p, int *old, int new)
{
	_Bool done;
	int there = *old;
	__asm__ __volatile__("lock cmpxchgl %[new], %[at]" : [at] "+m"(*p), "+a"(there), "=@cce"(done) : [new] "r"(new) : "memory");
	*old = there;
	return done;
}

_Bool mark_bit(long nr, unsigned long *p)
{
	_Bool was;
	__asm__ __volatile__("lock btsq %[bit], %[word]" : [word] "+m"(p[nr / 64]), "=@ccc"(was) : [bit] "r"(nr % 64) : "memory");
	return was;
}

/* a pair's two numbers onto another's, tried until nobody was between; how many turns it took. SEEN is what the caller last saw there, and what is seen now if that was wrong */
int pair_add(struct pair *p, struct pair *seen, struct pair by)
{
	_Bool held = 0;
	struct pair there = *seen;
	int turns;
	for (turns = 0; !held; turns++)
		__asm__ __volatile__("lock cmpxchg16b %[at]"
				     : "=@cce"(held), "+d"(there.hi), "+a"(there.lo), [at] "+m"(*p) : "c"(there.hi + by.hi), "b"(there.lo + by.lo) : "memory");
	if (turns > 1)
		*seen = there;
	return turns;
}
