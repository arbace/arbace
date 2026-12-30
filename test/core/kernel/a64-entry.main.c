/* a64-entry.c's harness */
#include <stdio.h>
int add(int, int), also_add(int, int), weak_one(void), twice(int *); long hide(long);
int main(void) { int v = 4; printf("%d %d %d %d %ld %d\n", add(1, 2), also_add(3, 4), also_add == add, weak_one(), hide(-5), twice(&v)); return 0; }
