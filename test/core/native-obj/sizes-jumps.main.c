/* Our own writing: sizes-jumps.c's other side. */
#include <stdio.h>
typedef unsigned long ul;
struct barge { int tons; char name[12]; };
struct lock { long level; int barges; struct barge barge[]; };
static _Alignas(16) char room[1024]; static _Alignas(16) char water[256];
void *basin(ul n) { (void)n; return room; }
void see(ul n) { printf(" %ld", (long)n); }
void covers(ul n, ul there) { printf(n >= there ? " enough" : " too few"); }
void keep(void *p) { (void)p; }
void through(int), through_known(int), through_named(int), through_given(int), through_part(int, ul), twice(int, int), not_through(int);
void last_leaves(struct lock *), all_leave(struct lock *), third_on(struct lock *), one_sails(struct lock *), counted_before(struct lock *), either_basin(int);
int main(void)
{
	struct lock *l = (struct lock *)water;
	for (int i = 0; i < 2; i++) {
		printf("shut %d\nthrough", i); through(i); printf("\nknown"); through_known(i); printf("\nnamed"); through_named(i); printf("\ngiven"); through_given(i); printf("\npart"); through_part(i, 5);
		printf("\ntwice"); twice(i, 0); twice(i, 1); printf("\nnot through"); not_through(i); printf("\neither"); either_basin(i); printf("\n");
	}
	l->barges = 6; printf("one sails"); one_sails(l); l->barges = 6; printf("\nbefore"); counted_before(l);
	l->barges = 6; printf("\nlast"); last_leaves(l); printf("\nthird"); third_on(l); printf("\nall"); all_leave(l); printf("\n");
	return 0;
}
