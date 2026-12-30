#include <stdio.h>
int first(void); int second(int);
int ask(int n) { return n + 1; }
int main(void) { printf("%d %d\n", first(), second(3)); return 0; }
