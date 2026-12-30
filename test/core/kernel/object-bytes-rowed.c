/* The rest of a table behind the address of one of its rows, by a number that the running program has: gcc 15.2 keeps that address as it is written and knows the table whatever moves the pointer on, though it sees
   the object that the table is in (doc/core/SPEC.md §15.83). A pointer moved on from the table's start is another matter: there it has the object alone (`from_second` stays unsaid). Judged with
   object-bytes-rowed.main.c, against gcc 15.2's object. A tram line of stops, written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-gcc-object */
/* c2r-lost: from_second */
/* c2r-flags: -fstrict-flex-arrays=3 */
/* c2r-mutant: run-rowed */
/* c2r-mutant: run-later-step */
typedef unsigned long size;
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
struct stop { int minute, seats; };
struct line { char name[12]; int stops; struct stop at[10]; char sign[5][7]; struct { int zone; struct stop near[4]; } branch[3]; long fare; };
extern struct line city;
void *borrow(size n) __attribute__((alloc_size(1)));
extern int step(void);

/* the stop behind the first one with no seats: the line's own object behind a pointer */
long after_full(void)
{
	struct line *l = &city;
	for (int i = 0; i < l->stops; i++) {
		struct stop *s = &l->at[i], *next;
		if (s->seats)
			continue;
		next = s + 1;
		return PART(next) * 1000 + PART(s);
	}
	return -1;
}
long stepped(int i) { struct line *l = &city; struct stop *s = &l->at[i]; if (step()) s++; return PART(s); }
long further(int i, int n) { struct line *l = &city; struct stop *s = &l->at[i]; s += n; return PART(s) * 1000 + PART(s + 1); }
long walked(int i) { struct line *l = &city; struct stop *s = &l->at[i]; while (step()) s++; return PART(s); }
long letter(int i) { struct line *l = &city; char *c = l->sign[i]; long all = PART(c); if (step()) c++; return all * 1000 + PART(c); }
long beside(int i, int j) { struct line *l = &city; struct stop *s = &l->branch[i].near[1]; long all = PART(s); s += j; return all * 1000 + PART(s); }
long rented(int i, int n) { struct line *l = borrow(n); struct stop *s = &l->at[i]; long all = PART(s); if (step()) s++; return all * 1000 + PART(s); }
/* a pointer that is stepped only after the question, or was before it was given another address: a paper strip filled from a mark, read cell by cell */
struct strip { unsigned mark; long cell[6]; };
long strip(struct strip *s)
{
	long *c = s->cell, all = PART((char *)c + s->mark);
	all = all * 10 + *c;
	c++;
	return all * 10 + *c;
}
long strips(struct strip *s, int n) { long all = 0; for (int i = 0; i < n; i++) { long *c = s->cell; all = all * 50 + PART(c + s->mark); c++; all += *c; } return all; }
long spliced(struct strip *s, struct strip *t) { long *c = s->cell, n = 0; for (; *c; c++) n++; c = t->cell; return n * 1000 + PART(c + n); }
/* no row's address */
long from_second(int i) { struct line *l = &city; struct stop *s = &l->at[1]; s += i; return PART(s); }
