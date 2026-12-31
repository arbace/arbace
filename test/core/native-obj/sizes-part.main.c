#include <stdio.h>
typedef unsigned long ul;
struct crate; extern struct cart cart;
static long room[64];
struct crate *found(void) { return (struct crate *)room; }
#define EACH(F) F(parts) F(parts_global) F(parts_unknown) F(parts_label) F(parts_seal) F(part_whole) F(part_whole_unknown) F(part_least) F(part_short) F(part_further) F(part_further_none) F(part_further_single) F(part_further_unknown)
#define SAY(f) ul f(void);
EACH(SAY)
#undef SAY
#define SAY(f) printf(#f " %ld\n", (long)f());
int main(void) { EACH(SAY) return 0; }
