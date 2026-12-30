/* object-inlined-kinds.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct weights { int left, right; };
int market(void *, struct weights, int), fair(void *, struct weights, int), noon(void *, int);
void counted(const void *pan, int n) { (void)pan; printf("counted %d\n", n); }
int strike(int hour, int bell) { return hour * 5 + bell; }
int laid(void *pan, int grams) { *(int *)pan += grams; return grams / 2; }
/* (noon is called nowhere: gcc knows its quarter, the text answers 0, so they part in what is counted) */
int main(void)
{
	struct weights w = { 9, 40 };
	int rope = 38, pan = 1;
	for (int stall = 0; stall < 8; stall++) { printf("%d\n", market(&rope, w, stall)); rope++; w.left -= 3; }
	printf("%d", fair(&pan, w, 7));
	printf(" %d\n", pan);
	return 0;
}
