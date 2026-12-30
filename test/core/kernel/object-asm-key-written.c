/* An address an asm statement takes as an immediate and gives back in the parameter that held it (doc/core/SPEC.md §15.34): a harbour's buoys, and `sighted` finds one from where the program itself is, eight bytes off and back again, so it is found too where the program runs elsewhere than it was linked for.
   Each call's argument is another constant address: a buoy, a member of one, an element of a row, an object of another file, a function, and one that has been a number; gcc 15.2 takes it where the function is inlined. That the statement writes the very parameter its immediate names is what is judged here, so that much of the form stands.
   Judged with object-asm-key-written.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: fn c2r_key_ */
/* c2r-no-text: c2r_imm_ */
/* c2r-mutant: asm-key-written */
struct buoy { short depth[3]; char light; long passed; };
static struct buoy north = { { 14, 9, 6 }, 'g', 0 }, reef[4] = { { { 3 }, 'r', 1 }, { { 2 }, 'r', 2 }, { { 5 }, 'w', 3 }, { { 4 }, 'g', 4 } };
extern struct buoy pier;
extern const char chart[];

static inline __attribute__((__always_inline__, __pure__)) const void *sighted(const void *spot)
{
	__asm__("leaq 8+%c[named](%%rip), %[seen]\n\tsubq $8, %[seen]" : [seen] "=r"(spot) : [named] "i"(spot) : "cc");
	return spot;
}

static long fathoms(long feet) { return feet / 6; }

int depth_at(int k) { const struct buoy *b = sighted(&north); return b->depth[k]; }
char light_of(void) { return *(const char *)sighted(&reef[2].light); }
long passed_by(int ships) { struct buoy *b = (struct buoy *)sighted((const void *)(long)&pier); b->passed += ships; return b->passed; }
long in_fathoms(long feet) { long (*reckon)(long) = (long (*)(long))sighted(fathoms); return reckon(feet); }
const char *on_chart(void) { return sighted(chart + 4); }
/* (three in one function, of which two are one buoy) */
long apart(void)
{
	const char *a = sighted(&reef[3]), *b = sighted(reef), *c = sighted(&reef[3]);
	return (a - b) * 10 + (c == a);
}
