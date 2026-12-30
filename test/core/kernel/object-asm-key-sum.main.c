/* object-asm-key-sum.c's harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct lamp { int lit, hours; };
extern struct lamp lamps[8];
void shelf(void), sums(void), bytes(void);
static void all(const char *what) { printf("%s", what); for (int i = 0; i < 8; i++) printf(" %d/%d", lamps[i].lit, lamps[i].hours); printf("\n"); }
int main(void) { shelf(); all("shelf"); sums(); all("sums"); bytes(); all("bytes"); return 0; }
