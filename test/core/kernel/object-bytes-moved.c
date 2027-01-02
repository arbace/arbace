/* What is left behind a pointer that the running program's steps moved on, where c2r once said only that gcc may know it (doc/core/SPEC.md §15.83): the rest of a row's table and of its object, a part's own bytes in such a row,
   a pointer kept and moved on again, one that an inline function hands back or that memory holds, an array allocated beside another one. A number handed on before the running program's step, a pointer stepped by a
   number and a pointer that the unit gives an object stay unsaid (`unsaid_*`). Judged with object-bytes-moved.main.c, against gcc 15.2's object. Written from that idea alone. Arbace's own. */
/* c2r-gcc-object */
/* c2r-lost: unsaid_number unsaid_step unsaid_object */
/* c2r-flags: -fstrict-flex-arrays=3 */
/* c2r-mutant: run-row */
/* c2r-mutant: run-row-part */
/* c2r-mutant: run-part-order */
/* c2r-mutant: run-part-kept */
/* c2r-mutant: run-round */
/* c2r-mutant: run-round-left */
/* c2r-mutant: run-gone */
/* c2r-mutant: run-gone-twice */
/* c2r-mutant: run-in-question */
/* c2r-mutant: run-kept-asked */
/* c2r-mutant: run-part-loaded */
/* c2r-mutant: run-null-room */
typedef unsigned long size;
typedef unsigned int u32;
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 0)
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
struct pair { long k, v; };
struct shelf { u32 n; struct pair row[8]; char label[6][16]; struct { char mark[4]; char text[12]; } card[5]; long end; };
struct room { struct shelf *left; struct pair own[4]; int at; };
struct annex { struct shelf *shut; };
/* what a shop's scales print in a day */
struct strip { u32 day; u32 mark[40]; char maker[12]; long seal; };
struct weighing { u32 grams, cents; };
extern struct shelf hall;
extern struct strip strip;
extern size sheets[4][64];
extern u32 turn;
void *fetch(size n) __attribute__((alloc_size(1)));
extern int step(void);

/* a row of a table */
long label_left(int i) { return LEFT(hall.label[i]) * 1000 + PART(hall.label[i]); }
long label_part(struct shelf *s, int i) { return PART(s->label[i]) * 1000 + PART(s->label[s->n % 6]); }
long letters(struct shelf *s, int i) { return PART(&s->label[i][3]) * 1000 + PART(&s->label[2][i]); }
long cards(struct shelf *s, int i) { return PART(&hall.card[i].text[i]) * 1000 + LEFT(hall.card[i].text); }
long sheet(void) { size *p = (size *)sheets[turn++ % 4]; return LEFT(p) * 10000 + PART(p); }
/* kept, and moved on */
long kept(struct shelf *s, int i) { struct pair *p = s->row, *q; p += i; q = &s->row[i]; return PART(p) * 1000 + PART(q); }
long kept_next(struct shelf *s, int i) { struct pair *p = &s->row[i], *q = p + 1; return PART(q) * 1000 + PART(p + 1); }
long turns(struct shelf *s, int n) { struct pair *p = s->row; long all = 0; while (n--) { all = all * 7 + PART(p); p += step(); } return all; }
long ones(struct shelf *s, int n) { struct pair *p = s->row; char *q = hall.label[1]; long all = 0; while (n--) { all = all * 5 + PART(p); p++; } do { q++; } while (step()); return all * 100 + PART(q); }
long after(int i) { return PART(hall.row + i + 1); }
/* what may be read from the newest N marks on, those of the day's sum (the last four) not counted, to the end of the strip */
long newest(int n) { u32 *mark = strip.mark + 36; mark -= n; return LEFT(mark); }
/* what an inline function hands back */
static inline char *slot(size at, char *from, u32 *room) { *room = 16 - at % 16; return from + at % 16; }
long slots(struct shelf *s, size at) { u32 room; char *to = slot(at, s->label[0] , &room); return LEFT(to) * 1000 + room; }
static struct pair *nth(struct pair *p, int i) { return p + i; }
long nths(struct shelf *s, int i) { struct pair *p = nth(s->row, i); return PART(p); }
/* a weighing is two marks of the strip; the strip's first two are the shop's number */
static inline struct weighing *weighed(int marks) { return (struct weighing *)(&strip.mark[2] + marks); }
static inline long room_for(const u32 *price) { return LEFT(price); }
long price_room(int marks) { return room_for(&weighed(marks)->cents); }
static inline long room_at_price(const struct weighing *w) { return LEFT(&w->cents); }
long later_price_room(int marks) { return room_at_price(weighed(marks) + turn); }
/* (asked of the call itself: unknown, but where the function is declared to have no effect) */
long weighing_room(int marks) { return LEFT(weighed(marks)); }
static inline __attribute__((const)) struct weighing *weighed_last(int ago) { u32 *end = &strip.mark[40]; return (struct weighing *)(end - 2 * ago); }
long last_room(int ago) { return LEFT(weighed_last(ago)); }
/* behind a pointer that memory holds */
long held(struct room *r, int i) { return PART(r->left->row + i + 1) * 1000 + PART(r->left->row + r->at); }
/* two blocks of rows, asked after both are there. The rule under test (null-there?) needs a product whose overflow is asked and that gives null then; the count is this fixture's own */
extern int unbuilt;
static inline __attribute__((__always_inline__, alloc_size(1, 2))) void *rowed(size rows, size each) { size all; if (__builtin_mul_overflow(rows, each, &all)) { unbuilt++; return 0; } return fetch(all); }
long both(u32 a, u32 b)
{
	char *k = rowed(a, 6), *v = rowed(b, 3);
	if (!k || !v) return -2;
	return (LEFT(v + b) * 1000 + LEFT(v)) * 1000 + LEFT(k);
}
/* gcc's bound may be the larger one: nothing is said, or no less */
long unsaid_number(struct shelf *s, int i) { char *p = s->label[0]; p++; p += i; return PART(p); }
long unsaid_step(struct shelf *s, int i) { char *p = s->label[0]; if (i) p++; return (size)PART(p) >= 96; }
long unsaid_once(int n) { char *p = hall.label[0]; while (n--) { p++; break; } return (size)PART(p) >= 96; }
void place(struct annex *a) { a->shut = &hall; }
long unsaid_object(struct annex *a, int i) { return (size)PART(&a->shut->label[i]) >= 96 - 16 * i; }
