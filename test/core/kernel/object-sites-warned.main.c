/* object-sites-warned.c's harness: c2r refuses that file by name, so this runs for its mutants alone (core-kernel c2r-objects-judge):
   gcc's object calls the function it warns of, 12. Arbace's own, EPL-1.0. */
#include <stdio.h>
unsigned long stepped(void);
extern unsigned long said;
int main(void) { stepped(); printf("said %lu\n", said); return 0; }
