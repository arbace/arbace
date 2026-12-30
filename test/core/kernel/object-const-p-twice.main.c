/* object-const-p-twice.c's harness: gcc's 11 and the Rust's 12 are both taken, 13 is not. Arbace's own, EPL-1.0. */
#include <stdio.h>
int by_way(void);
int main(void) { int n = by_way(); printf("%d\n", n == 11 || n == 12); return 0; }
