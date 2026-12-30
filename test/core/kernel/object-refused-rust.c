/* C that compiles, and whose Rust, written word for word, rustc refuses (doc/core/SPEC.md §15.74): a null pointer's member by address and an access of
   it in a branch no one takes, an index past the end in another, an asm goto that jumps to one of its two labels, and the address of a part of a
   union's member. Judged against gcc's object of this file, linked with object-refused-rust.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: null-place */
/* c2r-mutant: index-past */
/* c2r-mutant: asm-label-idle */
/* c2r-mutant: union-inner */
struct link { struct link *next; long weight; };
struct item { int id; struct { char tag; struct link at; } in; };
#define ITEM(p) ((struct item *)((char *)(p) - (char *)&((struct item *)0)->in.at))
long owner(struct link *l) { return ITEM(l)->id + l->weight; }
unsigned long far(void) { return (unsigned long)&((struct item *)0)->in.at.weight - (unsigned long)&((struct item *)0)->id; }
int guarded(int wrong) { if (wrong) *(int *)0 = 1; return wrong + 1; }
int wrong_read(int wrong) { return wrong ? ((struct item *)0)->id : 7; }
int table[4] = { 1, 2, 3, 4 };
int past(int i) { if (i > 3) return table[40]; return table[i]; }
int one_of_two(int x)
{
	asm goto ("testl %0, %0\n\tjne %l[set]" : : "r" (x) : "cc" : clear, set);
clear:
	return 0;
set:
	return x + 1;
}
union mixed { struct { char first; struct link one; } a; struct { struct link two; char last; } b; long words[4]; };
long parts(long v)
{
	union mixed m = { .words = { 0, 0, v, v + 1 } };
	struct link *p = &m.a.one;
	long *w = &m.b.two.weight, *z = &m.words[2];
	*w = 5;
	return p->weight * 100 + (long)p->next * 10 + *z;
}
