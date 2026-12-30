/* The bytes of a member reached through an array of structures that stands for its first element, `corner.shelf->label` (doc/core/SPEC.md §15.56). To gcc
   15.2 that is `corner.shelf[0].label`, whose own bytes are the answer though more of the shop follows; at a fixed address it is the array
   moved on by the member's offset, so what is left of the shelves. c2r took the label for an array with an open end, the whole shop, a check
   too late. Judged with object-bytes-row.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: os-row */
/* c2r-mutant: os-fixed */
#define ALWAYS static inline __attribute__((__always_inline__))
#define PART(p) __builtin_object_size(p, 1)
typedef unsigned long size;
void stop(size have, size want) __attribute__((__noreturn__, __cold__));
void use(void *);
struct box { int count; char label[4]; };
struct shop { int id; struct box shelf[3]; char open[20]; struct shop *next; };
struct chain { long n; struct shop shops[2]; };
struct shop corner;
struct chain chain;

ALWAYS void clear(void *p, size n, size have) { if (have < n) stop(have, n); __builtin_memset(p, 0, n); }
#define CLEAR(p, n) clear(p, n, PART(p))
int fixed(size n) { corner.open[0] = 5; CLEAR(corner.shelf->label, n); return corner.open[0]; }
int stack(size n) { struct shop s; use(&s); s.shelf[1].count = 6; CLEAR(s.shelf->label, n); return s.shelf[1].count; }
int kept(size n) { struct shop *p = &corner; p->shelf[1].count = 7; CLEAR(p->shelf->label, n); return p->shelf[1].count; }
int given(struct shop *p, size n) { p->shelf[1].count = 8; CLEAR(p->shelf->label, n); return p->shelf[1].count; }
void answers(size *a)
{
	struct shop s;
	use(&s);
	a[0] = PART(corner.shelf->label); a[1] = PART((&corner)->shelf->label); a[2] = PART((corner.shelf + 1)->label); a[3] = PART(corner.shelf[1].label);
	a[4] = PART(s.shelf->label); a[5] = PART((s.shelf + 1)->label); a[6] = PART((*s.shelf).label); a[7] = PART((&s)->shelf->label);
	a[8] = PART(chain.shops->shelf->label); a[9] = PART(chain.shops[1].shelf->label); a[10] = PART((&corner.shelf[1])->label); a[11] = PART(((struct shop *)&chain.shops[1])->open);
}
