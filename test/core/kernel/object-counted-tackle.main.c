// The harness of object-counted-tackle.c: the sizes are told, or, of a pointer that was taken back, whether they are no less than what is
// there.
#include <stdio.h>
struct tin { unsigned char flies; char fly[]; };
struct spool { int knots; int knot[]; };
struct diary { int days; long grams[]; };
struct bag { struct tin *tin; struct spool *spool; struct diary *diary; };
struct angler { int age; struct bag *bag; };
void bag_opened(struct bag *b, unsigned int i);
void angler_asked(struct angler *a, unsigned int i);
void fish_caught(struct bag *b, long grams);
void spool_changed(struct bag *b, struct spool *fresh);
void days_leafed(struct bag *b);
void flies_kept(struct tin *t, unsigned int i);
void knots_kept(struct spool *s, unsigned int i);
void grams_kept(struct diary *d);
void lure_kept(struct tin *t, unsigned int i);
void lure_tied(struct bag *b, unsigned int i, unsigned int tied, unsigned long there);
void knot_missed(struct spool *s, unsigned int i, unsigned int back);
void fly_dropped(struct tin *t, unsigned int i);

void told(const char *what, long all, long part) { printf("%s: %ld %ld\n", what, all, part); }
void covers(const char *what, unsigned long all, unsigned long part, unsigned long there)
{
	printf("%s: %s\n", what, all >= there && part >= there ? "covered" : "too few");
}

void part_covers(const char *what, unsigned long part, unsigned long there)
{
	printf("%s: %s\n", what, part >= there ? "covered" : "too few");
}

static _Alignas(16) char room[4][256];

int main(void)
{
	struct tin *tin = (struct tin *)room[0];
	struct spool *spool = (struct spool *)room[1], *fresh = (struct spool *)room[2];
	struct diary *diary = (struct diary *)room[3];
	struct bag bag = { tin, spool, diary };
	struct angler angler = { 61, &bag };

	tin->flies = 200;
	spool->knots = 7;
	fresh->knots = 12;
	diary->days = 5;
	bag_opened(&bag, 0);
	bag_opened(&bag, 3);
	bag_opened(&bag, 5);
	angler_asked(&angler, 2);
	fish_caught(&bag, 850);
	printf("the catch: %d %ld, flies %d\n", diary->days, diary->grams[5], tin->flies);
	days_leafed(&bag);
	flies_kept(tin, 0);
	flies_kept(tin, 197);
	flies_kept(tin, 198);
	knots_kept(spool, 2);
	knots_kept(spool, 7);
	grams_kept(diary);
	lure_kept(tin, 8);
	lure_kept(tin, 194);
	lure_tied(&bag, 8, 0, 6);
	lure_tied(&bag, 8, 2, 4);
	lure_tied(&bag, 194, 0, 2);
	lure_tied(&bag, 8, 6, 0);
	knot_missed(spool, 4, 0);
	knot_missed(spool, 4, 3);
	knot_missed(spool, 7, 1);
	fly_dropped(tin, 1);
	fly_dropped(tin, 198);
	spool_changed(&bag, fresh);
	/* nothing left */
	tin->flies = 0;
	fresh->knots = 0;
	diary->days = 0;
	bag_opened(&bag, 0);
	angler_asked(&angler, 0);
	days_leafed(&bag);
	flies_kept(tin, 0);
	knots_kept(fresh, 0);
	grams_kept(diary);
	return 0;
}
