/* Our own writing: counted.c's other side. */
#include <stdio.h>
static const void *last;
void own(const void *p) { last = p; }
void note(const void *p) { printf("%d ", p == last); }
int more(int x) { return x * 7; }
int a(int), b(int), c(int), d(int), e(int);
int main(void) { int s = a(1); s += b(2); s += c(3); s += d(4); s += e(5); printf("%d\n", s); return 0; }
