#include <stdio.h>
typedef unsigned long ul;
struct coat { short size; char lining[10]; };
struct peg { int number; struct coat coat; char ticket[9]; int hats[3]; };
struct cloakroom { long opened; char keeper[6]; int pegs; struct peg peg[]; };
void local(struct cloakroom *, int), at_once(struct cloakroom *, int), one_hat(struct cloakroom *, int), either(struct cloakroom *, int, int), after_the_bell(struct cloakroom *, int),
	two(struct cloakroom *, struct cloakroom *, int), round_all(struct cloakroom *, int), from_chest(ul), from_trunk(ul), kept_too(ul);
int numbers(struct cloakroom *, int);
void see(int level, ul bytes) { printf(" %d:%ld", level, (long)bytes); }
void bell(int i) { printf(" [bell %d]", i); }
void *chest(ul bytes) { static long room[200]; printf(" chest(%lu)", bytes); return room; }
#define RUN(f, ...) (printf(#f), f(__VA_ARGS__), putchar('\n'))
int main(void)
{
	static long here[60], there[60];
	struct cloakroom *c = (struct cloakroom *)here, *d = (struct cloakroom *)there;
	for (int i = 0; i < 8; i++) c->peg[i].number = 10 + i;
	const int counts[] = { 5, 1, 0, -2 };
	for (int k = 0; k < 4; k++) {
		c->pegs = counts[k]; d->pegs = 3; printf("%d pegs\n", c->pegs);
		for (int i = 0; i < 6; i += 2) { RUN(local, c, i); RUN(at_once, c, i); RUN(one_hat, c, i); RUN(either, c, i, 2); RUN(after_the_bell, c, i); RUN(two, c, d, i); printf(" %d\n", numbers(c, i)); }
		RUN(round_all, c, 4);
	}
	const ul ns[] = { 0, 20, 40, 77, 80, 200 };
	for (int i = 0; i < 6; i++) { RUN(from_chest, ns[i]); RUN(from_trunk, ns[i]); RUN(kept_too, ns[i]); }
	return 0;
}
