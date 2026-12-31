/* object-sites-tabled.c's harness (core-kernel c2r-objects-judge). Arbace's own. */
#include <stdio.h>
unsigned long tabled(int, unsigned long (*)(int)), unfollowed(void);
static unsigned long outer(int k) { return k + 40; }
int main(void) { printf("%lu %lu %lu\n", tabled(3, outer), tabled(8, outer), unfollowed()); return 0; }
