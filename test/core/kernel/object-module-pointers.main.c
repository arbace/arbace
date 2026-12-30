/* object-module-pointers.c's hosted harness (core-kernel c2r-objects-judge): each function by the name its callers know. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct hopper { int grain, husks; };
extern int turns;
int mill_open(void), mill_grind(int), grind(int), mill_other(void), mill_level(void), mill_both(void), mill_brake(void);
unsigned mill_sift(struct hopper *, unsigned char);
void mill_tip(struct hopper *);
__attribute__((ms_abi)) int mill_turned(int);
int main(void)
{
	struct hopper h = { 40, 2 };
	int n;
	/* (a statement a call: the functions change what the next one reads) */
	n = mill_open(); printf("open %d, %d turns\n", n, turns);
	n = mill_grind(4); printf("grind %d, %d turns\n", n, turns);
	n = mill_open(); printf("open %d, %d turns\n", n, turns);
	n = mill_sift(&h, 7); printf("sift %d, %d and %d\n", n, h.grain, h.husks);
	mill_tip(&h); printf("tip %d, %d turns\n", h.grain, turns);
	n = mill_turned(5); printf("turned %d\n", n);
	n = mill_brake(); printf("brake %d, %d turns\n", n, turns);
	n = mill_other(); printf("other %d, %d turns\n", n, turns);
	n = mill_both(); printf("both %d, %d turns\n", n, turns);
	n = mill_level(); printf("level %d, one name's function the other's: %d\n", n, mill_grind == grind);
	return 0;
}
