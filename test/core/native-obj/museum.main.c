/* Our own writing: museum.c's other side. */
#include <stdio.h>
int visit(int), window(int), hall(int);
int ask(int *at) { return ++*at; }
int main(void) { for (int r = 0; r < 7; r++) printf("%d %d %d\n", visit(r), window(r), hall(r)); return 0; }
