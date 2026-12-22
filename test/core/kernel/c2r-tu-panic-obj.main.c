/* The harness of c2r-tu-panic-obj.c (queue 831's fix round): it names the TU's object panic, so the crate's externs hold a
   `panic` that is no function. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int panic;
int tu_get(void);
int main(void) { printf("%d %d\n", tu_get(), panic); return 0; }
