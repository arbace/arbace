/* What a member of a local structure holds where the unit's own functions write it through a pointer (doc/core/SPEC.md §15.55): one of the numbers stored there, by any store that can come to
   it, or the running program's. In `level` it is 0 or what a byte read elsewhere gave, never a number above 30 that gcc knows, and gcc makes no call of too_high (15.2, -O1 and -O2): the
   byte itself (`plain`), under a condition (`some`), the greatest of several in a loop (`tallest`), through two functions and a copy of the pointer (`deep`), beside a buffer that is filled
   (`beside`), zeros by memset (`wiped`). c2r had no list of the stores and refused `level`. What must still be refused is in object-sites-members-refused.c. Judged with
   object-sites-members.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: too_high */
/* c2r-mutant: sites-members */
/* c2r-mutant: sites-knowing */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void too_high(void) __attribute__((__error__("above the brim")));
unsigned char poured(int);
struct jug { long id; unsigned char fill; char mark[6]; short lid; };
static int level(const struct jug *j) { unsigned long h = j->fill; if (__builtin_constant_p(h) && h > 30) too_high(); return j->fill + j->lid; }
static void once(struct jug *j, int k) { j->fill = poured(k); j->lid = 90; }
static void maybe(struct jug *j, int k) { if (k & 1) j->fill = poured(k); }
static void most(struct jug *j, int k) { for (int i = 0; i < k; i++) { unsigned char p = poured(i); j->fill = j->fill > p ? j->fill : p; } }
static void outer(void *v, int k) { struct jug *a = v, *b = a; once(b, k); b->id = k; }
int plain(int k) { struct jug j = { .fill = 0 }; once(&j, k); return level(&j); }
int some(int k) { struct jug j = { 4, 12 }; maybe(&j, k); return level(&j); }
int tallest(int k) { struct jug j = { .fill = 0, .lid = 1 }; most(&j, k); return level(&j); }
int deep(int k) { struct jug j = { 0 }; outer(&j, k); return level(&j) + (int) j.id; }
int beside(int k) { struct jug j = { .fill = 3 }; __builtin_memset(j.mark, k, sizeof j.mark); return level(&j) + j.mark[2]; }
int wiped(int k) { struct jug j; __builtin_memset(&j, 0, sizeof j); maybe(&j, k); return level(&j); }
