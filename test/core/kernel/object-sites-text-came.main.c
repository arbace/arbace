/* object-sites-text-came.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
int short_of(void), enough(void);
void tray(void *p, unsigned long n) { (void)p; printf("tray %lu\n", n); }
int main(void) { printf("%d\n", short_of()); printf("%d\n", enough()); return 0; }
