/* Our own writing: the caller of hosted-bounds.c. */
#include <stdio.h>
unsigned long four(void *), none(void *), opened(void *), mid(void *);
int main(void) { int a[8]; printf("%ld %ld %ld %ld\n", four(a), none(a), opened(a), mid(a)); return 0; }
