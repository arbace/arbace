/* Our own writing: typeof.c's other side. */
#include <stdio.h>
extern int asked; long bake(int *); struct jar { int label; unsigned char grams; }; int spill(const struct jar *, int);
int main(void) { int eggs = 6; long n = bake(&eggs); struct jar j = { 3, 200 }; printf("%ld %d %d %d\n", n, asked, spill(&j, 50), spill(&j, 60)); return 0; }
