/* Names of static functions that somebody outside the unit knows, and what holds them (doc/core/SPEC.md §15.53): each name is an alias that takes the function's attributes by GNU's `copy`, and a static object with the names'
   addresses, which nothing here reads, is kept by `used` in a section of its own. `board` is one with three such names among numbers, of functions of three types; it is the Rust's, as the functions and their names are, and goes back to the C shim whole under the mutant copy-body. A name whose `copy` may say how it is called stays refused, its pointer the C shim's: of another function than its own,
   of two, of one that is const, and of one of another convention. The task is this file's own, a mill whose levers hang on a board in the hall. The lines c2r-kept hold
   the holders of both objects to each other. A call by such a name: object-copy-called.c. Judged against gcc's object of this file, linked with object-module-pointers.main.c. Arbace's own, EPL-1.0. */
/* c2r-kept: board */
/* c2r-kept: keep_plain */
/* c2r-kept: keep_brake */
/* c2r-statics: keep_both keep_level keep_other keep_turned */
/* c2r-told: ok, in part: 1 of 7 functions stays in C; in C: the static keep_both: mill_both, of attribute copy: how it is called is not read, the static keep_level: mill_level, of attribute copy: how it is called is not read, the static keep_other: mill_other, of attribute copy: how it is called is not read, the static keep_turned: mill_turned, of attribute copy: how it is called is not read */
/* c2r-mutant: copy-body */
/* c2r-mutant: copy-stranger */
/* c2r-mutant: copy-any */
/* c2r-mutant: copy-first */
/* c2r-mutant: attr-used-keep */
#define A(...) __attribute__((__VA_ARGS__))
#define KEPT(sec) A(used, section(sec))
int turns;
/* one without a copy, of an external function */
int grind(int sacks) { turns += sacks; return turns * 2; }
int mill_grind(int) A(alias("grind"));
static void *KEPT(".plain.data") keep_plain = (void *)(unsigned long)&mill_grind;
/* the levers: one function kept whether anybody calls it or not, one that may stand unused, one in a place of its own; each hangs on the board by the name the miller knows */
struct hopper { int grain, husks; };
static int A(used, section(".begin.text")) wheel_on(void) { turns = turns * 2 + 1; return turns - 4; }
int mill_open(void) A(copy(wheel_on)) A(alias("wheel_on"));
static unsigned A(unused, cold) sift(struct hopper *h, unsigned char mesh) { int lost = h->grain % mesh; h->grain -= lost; h->husks += lost; return h->husks * 3u; }
unsigned mill_sift(struct hopper *, unsigned char) A(copy(sift)) A(alias("sift"));
static void A(section(".loft.text"), noinline) tip(struct hopper *h) { turns -= h->grain; h->grain = 0; }
void mill_tip(struct hopper *) A(copy(tip)) A(alias("tip"));
static struct { short floor; int (*start)(void); struct { unsigned (*by)(struct hopper *, unsigned char); unsigned char mesh; } fine; void (*empty)(struct hopper *); } board KEPT(".board.data") = { 3, mill_open, { mill_sift, 7 }, mill_tip };
/* a function that stays in the C shim for its statement, and its alias with it; the pointer is the Rust's all the same */
static int A(section(".end.text"), cold, noinline) brake(void) { double d = turns; __asm__("fchs" : "+t"(d)); return (int)d; }
int mill_brake(void) A(copy(brake)) A(alias("brake"));
static void *KEPT(".brake.data") keep_brake = (void *)(unsigned long)&mill_brake;
/* the copy is another function's than the alias's, one whose calls may be dropped */
static int A(section(".begin.text"), cold, const, unused) wheel_size(void) { return 12; }
int mill_other(void) A(copy(wheel_size)) A(alias("wheel_on"));
static void *KEPT(".other.data") keep_other = (void *)(unsigned long)&mill_other;
/* and one of two, on two declarations */
int mill_both(void) A(copy(wheel_on));
int mill_both(void) A(copy(wheel_size)) A(alias("wheel_on"));
static void *KEPT(".both.data") keep_both = (void *)(unsigned long)&mill_both;
/* what `const` says is about its calls */
static int A(const, noinline) level(void) { return 7; }
int mill_level(void) A(copy(level)) A(alias("level"));
static void *KEPT(".call.data") keep_level = (void *)(unsigned long)&mill_level;
/* a convention that is another's */
static int A(ms_abi, noinline) turned(int by) { return by - turns; }
int A(ms_abi) mill_turned(int) A(copy(turned)) A(alias("turned"));
static void *KEPT(".call.data") keep_turned = (void *)(unsigned long)&mill_turned;
