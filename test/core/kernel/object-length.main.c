/* The harness of object-length.c: the section's length. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern char __start_walked[], __stop_walked[];
long sum(void);
int main(void) { printf("%ld %ld\n", sum(), (long)(__stop_walked - __start_walked)); return 0; }
