// Fixture of c2r's objects: a ferry's deck. The cars stand in an array with its count (`counted_by`), crates come from a store that says how many bytes it gives (alloc_size), and in the breath
// that hands on an address something changes what its size is reckoned by: a car leaves and the count with it, an arm of `?:` forgets what was asked. gcc reads each where the address is made,
// c2r where the sizes are written down, behind that: what may have changed between is said to be lost, never a smaller number. Which of a call's arguments comes first C leaves open, so there
// the least of the two counts is asked for. What nothing can have changed keeps its size, and so does a `?:` of which the text has one arm alone. SPEC: doc/core/SPEC.md §15.83. Arbace's own.
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-gcc-object */
/* c2r-rows: lost car_leaves car_left first_leaves counted_before counted_beside either_crate either_kept other_crate both_asked weighed_by_name best_asked last_car deck_closes deck_closing third_car deck_by_itself deck_then crate_again */
/* c2r-rows: wide plate_room plate_past plate_given */
/* c2r-mutant: run-reread */
/* c2r-mutant: run-reread-count */
/* c2r-mutant: run-reread-local */
/* c2r-mutant: run-reread-order */
/* c2r-mutant: run-reread-arms */
/* c2r-mutant: run-counted-still */
/* c2r-mutant: run-gone-reread */
/* c2r-mutant: run-reread-handlers */
/* c2r-mutant: run-gone-on */
/* c2r-mutant: run-reread-own */
/* c2r-mutant: run-arm-gone */
/* c2r-mutant: os-alias */
/* c2r-mutant: os-pure-within */
/* c2r-mutant: os-part-counted */
/* c2r-mutant: os-part-counted-kept */

#define ALL(p) __builtin_dynamic_object_size(p, 0)
#define PART(p) __builtin_dynamic_object_size(p, 1)
#define ALWAYS static inline __attribute__((always_inline))

struct car { int axles; char plate[20]; long weight; };
struct deck { const char *name; int cars; struct car car[] __attribute__((counted_by(cars))); };
struct crate { long mark; int apples[]; };

void read_out(const char *what, unsigned long all);
void covers(const char *what, unsigned long all, unsigned long there);
void horn(int times);
struct crate *crate_from_store(unsigned long bytes) __attribute__((alloc_size(1)));

struct car towed[5];

ALWAYS void room(const char *what, const void *const on, unsigned long there) { covers(what, ALL(on), there); }
ALWAYS void room_and(const char *what, const void *const on, int cars, unsigned long there) { covers(what, ALL(on), there); horn(cars); }
ALWAYS void and_room(const char *what, int cars, const void *const on, unsigned long there) { horn(cars); covers(what, ALL(on), there); }
ALWAYS void plate_room(const char *what, const void *const on, unsigned long there) { covers(what, PART(on), there); }
ALWAYS void told(const char *what, const void *const on) { read_out(what, ALL(on)); }

ALWAYS int leaves(struct deck *d, int cars) { d->cars = cars; return cars; }
ALWAYS int aboard(struct deck *d) { return d->cars; }
ALWAYS struct crate *crate(int apples) { return crate_from_store(sizeof(struct crate) + apples * sizeof(int)); }
ALWAYS struct car *car_at(struct deck *d, int i) { return &d->car[i]; }
ALWAYS const void *shown(const void *car, int cars) { horn(cars); return car; }

/* the count changes in another argument */
void car_leaves(struct deck *d) { room_and("the deck, a car leaves", d->car, leaves(d, 1), sizeof(struct car)); }
void car_left(struct deck *d) { and_room("the deck, a car left", leaves(d, 1), d->car, sizeof(struct car)); }
void first_leaves(struct deck *d, int i) { room_and("from one car on, and one leaves", &d->car[i], leaves(d, i + 1), sizeof(struct car)); }
/* in the function that gives the address, or around it */
ALWAYS struct car *cars_then(struct deck *d, int cars) { struct car *c = d->car; d->cars = cars; return c; }
void counted_before(struct deck *d) { int cars = d->cars; struct car *c = cars_then(d, 1); room("counted before one left", c, cars * sizeof *c); }
void counted_beside(struct deck *d) { const void *c = shown(d->car, leaves(d, 1)); room("shown while one left", c, sizeof(struct car)); }
/* in the function that gives a place on the deck, once its address is made: by what the return still does, and by a handler of `cleanup`, behind the return or behind the expression */
ALWAYS void one_stays(int **cars) { **cars = 1; }
ALWAYS struct car *front(struct deck *d) { return d->car; }
#define CLOSING int *cars __attribute__((cleanup(one_stays))) = &d->cars
ALWAYS struct car *drives_off(struct deck *d) { return &d->car[--d->cars]; }
ALWAYS struct car *closed(struct deck *d, int i) { CLOSING; return &d->car[i]; }
void last_car(struct deck *d) { room("the last car drives off", drives_off(d), sizeof(struct car)); }
void deck_closes(struct deck *d, int i) { int cars = d->cars; const void *c = closed(d, i); room("the deck closes", c, (cars - i) * sizeof(struct car)); }
void deck_closing(struct deck *d) { int cars = d->cars; const void *c = ({ CLOSING; front(d); }); room("and closes again", c, cars * sizeof(struct car)); }
/* further on than what another function gave */
ALWAYS struct car *third(struct deck *d) { return front(d) + 2; }
void third_car(struct deck *d) { room("from the third car on", third(d), (d->cars - 2) * sizeof(struct car)); }
/* a pointer that is given what its own value leads to, asked where that stands and behind it */
void deck_by_itself(struct deck *d) { const void *p = d; int cars = d->cars; room("the deck by way of itself", (p = ((const struct deck *)p)->car), cars * sizeof(struct car)); }
void deck_then(struct deck *d) { const void *p = d; int cars = d->cars; p = ((const struct deck *)p)->car; room("and then", p, cars * sizeof(struct car)); }
void crate_again(struct deck *d, int big) { const void *p = crate(7), *q = big ? (const void *)p : d->car; int cars = d->cars, was = p == q; room("the same crate or the deck", (p = p == q ? (const void *)crate(9) : d->car), was ? 9 * sizeof(int) : cars * sizeof(struct car)); }
/* counted or closed before the address is made: known */
ALWAYS struct car *drives_on(struct deck *d, int i) { { CLOSING; horn(*cars); } d->cars = i + 2; return &d->car[i]; }
void car_drives_on(struct deck *d, int i) { told("a car drives on", drives_on(d, i)); told("from the front", front(d)); }
/* nothing changes, or what was made was kept before */
void car_stays(struct deck *d) { room_and("the deck, counted", d->car, aboard(d), d->cars * sizeof(struct car)); told("and still", d->car); }
void car_kept(struct deck *d) { struct car *c = d->car; int n = leaves(d, 1); told("the deck before", c); told("the deck after", d->car); horn(n); }
void car_by_call(struct deck *d, int i) { ({ struct car *c = car_at(d, i); int n = leaves(d, i + 1); told("a car by its call", c); horn(n); }); }

/* an arm changes what was asked */
void either_crate(int big) { int was = big; room("a crate", (big ? (big = 0, crate(9)) : crate(2))->apples, (was ? 9 : 2) * sizeof(int)); horn(big); }
void either_kept(int big) { int was = big; struct crate *c = big ? (big = 0, crate(9)) : crate(2); room("a crate, kept", c->apples, (was ? 9 : 2) * sizeof(int)); horn(big); }
void other_crate(int big) { int was = big; struct crate *c = crate(3); room("the other crate", (big ? c : ({ big = 1; crate(7); }))->apples, (was ? 3 : 7) * sizeof(int)); horn(big); }
void both_asked(int big, int red) { int was = big && red; room("a big red crate", (big && red ? (red = 0, crate(9)) : crate(2))->apples, (was ? 9 : 2) * sizeof(int)); horn(red); }
/* and one that changes nothing the other is reckoned by */
void arm_apart(struct deck *d, int big) { const void *p = big ? (const void *)d->car : crate(5)->apples; told("the deck or a crate", p); }

/* an arm that a constant leaves out */
void no_car(struct deck *d, int i) { told("no car", 0 ? car_at(d, i)->plate : (char *)d->car); told("a car for sure", 1 ? car_at(d, i)->plate : (char *)d->car); }
void no_crate(int n) { told("no second crate", (0 ? crate(n) : crate(n + 1))->apples); if (0) told("never", crate(n)->apples); }

/* what gcc knows and c2r doesn't, each with its row: by a function's other name, in the question itself of a pure function's, and past the count, where gcc has nothing of a plate */
static void weighed(const void *on) { covers("weighed", ALL(on), sizeof towed - 4); }
extern void weighed_too(const void *on) __attribute__((alias("weighed")));
void weighed_by_name(void) { weighed_too(towed->plate); }
ALWAYS __attribute__((pure)) struct car *best(int i) { return &towed[i]; }
void best_asked(int i) { covers("the best one's plate", ALL(best(i)->plate), sizeof towed - i * sizeof(struct car) - 4); }
void plate_past(struct deck *d, int i) { covers("a plate past the last car", PART(d->car[i].plate), i < d->cars ? 20 : 0); }
void plate_kept(struct deck *d, int i, int towing) { struct car *c = &d->car[i]; if (towing) c = &d->car[1]; plate_room("a plate past it, kept", c->plate, i < d->cars || towing ? 20 : 0); }
void plate_given(struct deck *d, int i) { const char *plate = car_at(d, i)->plate; covers("a plate past it, given", PART(plate), i < d->cars ? 20 : 0); covers("and by the call", PART(car_at(d, i)->plate), i < d->cars ? 20 : 0); }
