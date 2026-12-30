/* object-flex-static.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct course { char name[7]; const struct course *after; unsigned char n; struct { char dish[5]; const void *price; int (*spice)(int); } dishes[]; };
extern const struct course menu;
extern struct sign { unsigned len; char text[]; } sign;
int dish(int, int), total(void), push(int), letter(int), links(void), sizes(void);
const struct course *next(int);
int hot(int v) { return v * 7; }
int main(void)
{
	printf("%d %d %d\n", dish(0, 3), dish(1, 3), next(0) == &menu);	/* 2029 0 1 */
	printf("%s %s %d %d\n", menu.dishes[1].dish, next(1)->name, menu.dishes[0].spice(4), menu.dishes[1].spice == 0);	/* ice soup 5 1 */
	printf("%d %d ", total(), push(1));	/* 149 715 */
	printf("%d %d %d\n", push(1), letter(0), letter(3));	/* 716 111110 110119 */
	strcpy(sign.text, "shut");
	printf("%s %d %d\n", sign.text, links(), sizes());	/* shut 1535 241604 */
	return 0;
}
