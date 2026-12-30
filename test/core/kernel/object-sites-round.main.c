#include <stdio.h>
struct bead { int weight; char hue[8]; };
static int left = 5;
int more(void) { return left-- > 0; }
void met(void *p) { struct bead *b = p; b->weight = 9; }
int turns(int);
int main(void) { printf("%d", turns(2)); left = 5; printf(" %d\n", turns(7)); return 0; }
