/* object-assign-local.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct box { int size, count[6]; };
int shelf[8]; struct box boxes[4]; int weigh(int n) { return n; }
int by_block(int), by_pointer(int), next_to(int), in_box(int), by_comma(int), by_choice(int), by_argument(int), converted(int), twice(int), its_own(int), apart(int), only_read(int), added(int); void whole(int), ends(int *, int);
static void show(const char *what, int r)
{
	printf("%s %d:", what, r);
	for (int i = 0; i < 8; i++) { printf(" %d", shelf[i]); shelf[i] = 0; }
	for (int i = 0; i < 4; i++) { printf(" %d", boxes[i].size); for (int k = 0; k < 6; k++) { printf(",%d", boxes[i].count[k]); boxes[i].count[k] = 0; } boxes[i].size = 0; }
	putchar('\n');
}
int main(void)
{
	show("block", by_block(1)); show("pointer", by_pointer(5)); show("next", next_to(1)); show("box", in_box(1)); whole(1); show("whole", 0);
	show("comma", by_comma(1)); show("choice", by_choice(1)); show("no choice", by_choice(0)); show("argument", by_argument(4)); show("converted", converted(4)); show("twice", twice(5));
	show("own", its_own(4)); show("apart", apart(1)); show("read", only_read(3)); show("added", added(1));
	ends(shelf, 6); show("ends", 0);
	return 0;
}
