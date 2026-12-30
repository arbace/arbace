/* object-unsized-own.c's harness: each table read and written through its function, then the sizes, the sums, the whole table through its address and the pointers that initializers gave. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct change { const char *bell; int beats; struct change *next; };
extern struct change chimes[];
struct change *step(int n);
const char *bell(int n);
int pause_after(int n), ring(int n), far_bell(int n), chime(int n), bells(void), whole(void);
long size(int n);
void move(int n);
int (*three_rung(void))[3], (*all_after(void))[], (*three_after(void))[3], rung_so_far(void), rung_after(void), held(void);
int is_rung(int (*all)[]), is_rung_after(int (*all)[], int (*three)[3]);
char first(void);
int (*all_rung(void))[];
int main(void)
{
	for (int n = 0; n < 3; n++) {
		int once = ring(n), twice = ring(n);
		printf("%s: %d beats, pause %d, rung %d then %d\n", bell(n), step(n)->beats, pause_after(n), once, twice);
	}
	printf("before the last: %s\n", step(2)->next->bell);
	int a = far_bell(0), b = far_bell(1), c = far_bell(1);
	printf("far %d %d %d, chimes %d %d\n", a, b, c, chime(0), chime(1));
	printf("card %c, bells %d, all %d %d %d\n", first(), bells(), (*all_rung())[0], (*all_rung())[1], (*all_rung())[2]);
	printf("sizes %ld %ld %ld %ld, past the second %ld, whole %d\n", size(0), size(1), size(2), size(3), size(4), whole());
	printf("rung: %d %d, held %d, the same %d %d %d %d\n", rung_so_far(), rung_after(), held(), is_rung(all_after()), is_rung(three_rung()), is_rung_after(all_rung(), three_after()), is_rung_after(0, three_rung()));
	move(-1);
	printf("moved: %d %d %d, whole %d\n", step(0)->beats, step(1)->beats, step(2)->beats, whole());
	chimes[1].beats = 12;
	printf("the hour now %d\n", chime(1));
	return 0;
}
