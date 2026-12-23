// The reference rungs' forms that c2r has with C2R_REFS=1 alone (SPEC.md §15.7.2): a string literal's rest as a slice.
// c2r-ref: length.s slice
#include <stdio.h>
static int length(const char *s) { int n = 0; while (s[n]) n++; return n; }
int main(void) { printf("%d %d %d\n", length("more" + 1), length("" ), length(2 + "\xff\x80\x7f")); return 0; }
