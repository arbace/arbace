/* Our own writing: only the south one stands. */
#include <stdio.h>
struct lamp { int reach; struct lamp *next; }; struct lamp south = { 7, 0 }; extern struct lamp harbour;
int seen(void), warned(int), *reach_of(int), lit(void); struct lamp *nearest(int);
int main(void) { printf("%d %d %d %d %d %d %d\n", seen(), warned(5), nearest(0) == &harbour, nearest(1) == &south, *reach_of(0), *reach_of(1), lit()); return 0; }
