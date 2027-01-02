// The C beside object-ferry-deck.c: a deck of six cars.
#include <stdio.h>
#include <stdlib.h>

struct car { int axles; char plate[20]; long weight; };
struct deck { const char *name; int cars; struct car car[]; };
struct crate;

void car_leaves(struct deck *d);
void car_left(struct deck *d);
void first_leaves(struct deck *d, int i);
void counted_before(struct deck *d);
void counted_beside(struct deck *d);
void last_car(struct deck *d);
void deck_closes(struct deck *d, int i);
void deck_closing(struct deck *d);
void third_car(struct deck *d);
void deck_by_itself(struct deck *d);
void deck_then(struct deck *d);
void crate_again(struct deck *d, int big);
void car_drives_on(struct deck *d, int i);
void car_stays(struct deck *d);
void car_kept(struct deck *d);
void car_by_call(struct deck *d, int i);
void either_crate(int big);
void either_kept(int big);
void other_crate(int big);
void both_asked(int big, int red);
void arm_apart(struct deck *d, int big);
void no_car(struct deck *d, int i);
void no_crate(int n);
void weighed_by_name(void);
void best_asked(int i);
void plate_past(struct deck *d, int i);
void plate_kept(struct deck *d, int i, int towing);
void plate_given(struct deck *d, int i);

void read_out(const char *what, unsigned long all) { printf("%s: %ld\n", what, (long)all); }
void covers(const char *what, unsigned long all, unsigned long there) { printf("%s: %s\n", what, all >= there ? "enough" : "too few"); }
void horn(int times) { printf("horn %d\n", times); }
struct crate *crate_from_store(unsigned long bytes) { static long store[64]; printf("%lu bytes from the store\n", bytes); return (struct crate *)store; }

int main(void)
{
	struct deck *d = calloc(1, sizeof *d + 8 * sizeof(struct car));
	d->name = "upper";
#define DECK(call) (d->cars = 6, call)
	DECK(car_leaves(d)); DECK(car_left(d)); DECK(first_leaves(d, 2)); DECK(counted_before(d)); DECK(counted_beside(d));
	DECK(last_car(d)); DECK(deck_closes(d, 1)); DECK(deck_closing(d)); DECK(third_car(d)); DECK(car_drives_on(d, 3));
	DECK(deck_by_itself(d)); DECK(deck_then(d)); DECK(crate_again(d, 0)); DECK(crate_again(d, 1));
	DECK(car_stays(d)); DECK(car_kept(d)); DECK(car_by_call(d, 2));
	for (int i = 0; i < 2; i++) { either_crate(i); either_kept(i); other_crate(i); both_asked(i, 0); both_asked(i, 1); DECK(arm_apart(d, i)); }
	DECK(no_car(d, 3)); no_crate(4);
	weighed_by_name(); best_asked(2);
	DECK(plate_past(d, 1)); DECK(plate_past(d, 7)); DECK(plate_kept(d, 7, 0)); DECK(plate_kept(d, 7, 1)); DECK(plate_given(d, 1)); DECK(plate_given(d, 7));
	free(d);
	return 0;
}
