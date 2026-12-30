/* Our own writing: tram.c's other side. */
#include <stdio.h>
int depot(int), bells(int), line(int), loops(int), turns(int), yard(int);
int main(void) { for (int n = 0; n < 9; n++) printf("%d %d %d %d %d %d\n", depot(n), bells(n), line(n), loops(n), turns(n), yard(n)); return 0; }
