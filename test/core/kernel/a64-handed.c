/* An assertion of a function that gcc inlines, whose callers come to the call by a condition that hangs on a question of __builtin_constant_p (doc/core/SPEC.md §15.55): the text may answer that one otherwise, and so come to the call where gcc's program doesn't. What the assertion says there hangs on what the text hands the
   function at that call alone. A troupe on the road: `seat` counts the rows left over when the guests sit four to a row, one row kept for latecomers, and asks about that number. In `play` and `replay`, and in `matinee` through one function more, the text hands the unknown, a tent with room for all; in `at_home` exactly the rows
   that are wanted; in `hired` a size that only the running program has, of which the text's answer is 0. So it never comes to `crowds`. In `hang_low` it does come to `falls`, handed what is left of a beam of 8 bytes past the fourth, behind a question that gcc answers 1 and the text 0: that number nobody says from the call alone, and it is
   no unknown. Nor is it said over five functions (`lodge`, from `winter`). `park` has its address taken and takes no answers of its callers. The task is this file's own. a64-handed.o is gcc 15.2's object of this very text with these options, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-handed.o */
/* c2r-refuses: hang_low an assertion c2r cannot decide: the call of falls under a condition that asks __builtin_constant_p, where gcc inlines hang */
/* c2r-refuses: lodge an assertion c2r cannot decide: the call of freezes, which the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-printed: ask_cook ask_groom ask_maid ask_porter at_home beam hang hang_behind hang_home hired matinee park play play_own replay seat usher winter yard */
/* (replay's first size is of a member given just before, which c2r reads too, SPEC §15.83: what it says there and what the object says are one) */
/* c2r-agreed: 2 */
/* c2r-place: seat crowds trap */
/* c2r-place: hang falls empty */
/* c2r-mutant: text-handed */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
#define ROOM(p) __builtin_object_size(p, 0)
typedef unsigned long size;
void crowds(void) __attribute__((__error__("more rows than the tent has")));
void falls(void) __attribute__((__error__("a peg past the end of the beam")));
void freezes(void) __attribute__((__error__("no room at the inn")));
void jams(void) __attribute__((__error__("a wagon stands in the gate")));
struct troupe { unsigned lamps; int guests; };
struct bench { long rows[3]; };
struct wagon { long wheels; struct bench *tent; };
extern long oak[1], ash[1];
int peer(struct troupe *);
void *raise(size) __attribute__((__alloc_size__(1)));
void sing(void *, int);
#define DARK(t) (KNOWN((t)->lamps) ? !(t)->lamps : peer(t))
/* how many sit in the last row, or -1 where there are too few rows */
ALWAYS int seat(size tent, size guests)
{
	long spare = (long)(tent / 8) - (long)(guests / 4 + 1);
	if (spare >= 0) return guests & 3;
	if (KNOWN(spare)) crowds();
	return -1;
}
int play(struct troupe *t, struct bench *b) { int last; if (DARK(t)) return -1; last = seat(ROOM(b), 11); sing(b, last); return t->guests; }
int play_own(struct troupe *t) { struct bench mine = { { 1, 2, 3 } }; return play(t, &mine); }
int replay(struct troupe *t, struct wagon *w)
{
	int last;
	if (DARK(t)) return -4;
	w->tent = raise(t->guests);
	last = seat(__builtin_dynamic_object_size(w->tent, 0), 9);
	peer(t);
	last += seat(ROOM(w->tent), 10);
	sing(w->tent, last);
	return last;
}
ALWAYS int usher(size tent, size guests) { return 1 + seat(tent, guests); }
int matinee(struct troupe *t, struct bench *b) { if (DARK(t)) return -2; sing(b, usher(ROOM(b), 8)); return t->guests; }
int hired(struct troupe *t, size cloth) { void *p = raise(cloth); if (DARK(t)) return -3; sing(p, seat(__builtin_dynamic_object_size(p, 0), 11)); return t->guests; }
/* three rows, and three are wanted */
static struct bench home;
int at_home(struct troupe *t) { if (DARK(t)) return -5; sing(&home, seat(ROOM(&home), 8)); return t->guests; }
/* five functions from the caller to the assertion: nobody looks so far */
ALWAYS int lodge(size inn, size sleepers)
{
	size rooms = inn / 16;
	if (sleepers > rooms * 2 && KNOWN(rooms)) freezes();
	return sleepers % 2;
}
ALWAYS int ask_groom(size inn, size sleepers) { return 2 * lodge(inn, sleepers); }
ALWAYS int ask_maid(size inn, size sleepers) { return 3 + ask_groom(inn, sleepers); }
ALWAYS int ask_cook(size inn, size sleepers) { return 5 * ask_maid(inn, sleepers); }
ALWAYS int ask_porter(size inn, size sleepers) { return 7 - ask_cook(inn, sleepers); }
int winter(struct troupe *t, struct wagon *w) { if (DARK(t)) return -7; w->tent = raise(t->guests); peer(t); return ask_porter(ROOM(w->tent), 5); }
/* its address is taken, so its own answers are 0 */
static inline int park(size ground, size wagons)
{
	size free = ground - wagons * 8;
	if (KNOWN(free)) { if (free > ground) jams(); return wagons; }
	return 0;
}
int (*gate)(size, size) = park;
int yard(struct troupe *t, struct wagon *w) { if (DARK(t)) return -8; w->tent = raise(t->guests); peer(t); return park(ROOM(w->tent), 2); }
/* two pegs of four bytes a coat: once on a bench of 24 bytes, and in `hang_low` on what is left of a beam */
ALWAYS int hang(size wood, size coats) 
{
	size pegs = coats * 2, left = wood / 4 - pegs;
	if (left <= wood / 4) return pegs;
	if (KNOWN(left)) falls();
	return 0;
}
static inline void *beam(int n) { return n > 2 ? oak : ash; }
ALWAYS int hang_behind(char *wood, size coats) { return hang(ROOM(wood + 4), coats); }
int hang_home(struct troupe *t) { if (DARK(t)) return -6; return hang(ROOM(&home), 3); }
int hang_low(void) { int k = 1; while (k < 40) k *= 3; if (KNOWN(k)) return k; return hang_behind(beam(k), 2) + peer(0); }
