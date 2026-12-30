/* Where the running program has only the whole object's rest for a part that gcc 15.2 may know the bytes of: a part's address handed on and moved there, a row's that a number of the running program's chose, a union's first member (doc/core/SPEC.md
   §15.83). The number is never less than gcc's, so no check stops what gcc's lets by, and one may let by what gcc's stops: each such question has a row `wide` in the unit's record, not `run`, or `lost` where the running program has nothing. Judged with object-bytes-wide.main.c.
   A baker's trays, written from that idea alone. Arbace's own, EPL-1.0. */
/* c2r-gcc-object */
/* c2r-rows: wide behind_mark leaned two_moved */
/* c2r-lost: filled row */
/* c2r-flags: -fstrict-flex-arrays=3 */
/* c2r-mutant: run-wide */
/* c2r-mutant: run-part-all */
/* c2r-mutant: run-by-body */
typedef unsigned long size;
#define INSIDE static inline __attribute__((__always_inline__))
#define PART(p) __builtin_dynamic_object_size(p, 1)
struct tray { char mark[8]; long loaves; };
union dough { char text[24]; long all[3]; };
struct shop { union dough d; long till[2]; };
void look(void *), too_many(size, size);
extern int which(void);
INSIDE void behind_mark(char *m, size n) { m += 3; if (n > PART(m)) too_many(n, PART(m) > 0); }
INSIDE void filled(union dough *d, size n) { char *t = d->text; if (n > PART(t + 4)) too_many(n, PART(t + 4) > 0); }
void one(size n) { struct tray t; look(&t); behind_mark(t.mark, n); look(&t); }
void row(size n) { struct tray t[4]; look(t); behind_mark(t[which() & 3].mark, n); look(t); }
void dough(size n) { struct shop s; look(&s); filled(&s.d, n); look(&s); }
/* the part's own bytes, no word of the whole */
long plain(struct tray *t, int i) { char *m = t->mark; m += i; return PART(m); }
/* one of two parts by the way taken: gcc has the bytes of the one the program came by. A step into an array that is the whole object loses nothing; one into a member loses the member, and the most of the two is all that is said */
static struct { char sign[8]; char shelf[24]; long price; } stall; static char oven[64];
long two(int hot) { char *p = stall.shelf; if (hot) p = oven + 3; return PART(p); }
long two_moved(int hot) { char *p = stall.shelf + 2; if (hot) p = oven; return PART(p); }
/* a block whose function has alloc_size of one number and a body that takes another: gcc has the attribute's where it leaves the function where it is, for its length; which that is c2r can't tell */
void *shovel(size n) __attribute__((__alloc_size__(1)));
void stoke(int), sweep(int);
__attribute__((__alloc_size__(1))) void *oven_of(size loaves) { stoke(1); sweep(1); stoke(2); sweep(2); stoke(3); sweep(3); stoke(4); sweep(4); return shovel(loaves + 100); }
__attribute__((__alloc_size__(1))) void *plain_oven(size loaves) { stoke(1); return shovel(loaves); }
long leaned(void) { char *o = oven_of(8); return PART(o) >= 8; }
long level(void) { char *o = plain_oven(8); return PART(o); }
