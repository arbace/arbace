#include <stdio.h>
int out(int n) { return n + 1; }
int known(int), turns(int), copy(int), ways(int), lays(int), asked(int);
int main(void) { for (int n = 0; n < 4; n++) printf("%d %d %d %d %d %d\n", known(n), turns(n), copy(n), ways(n), lays(n), asked(n)); return 0; }
