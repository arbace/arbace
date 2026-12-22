/* queue 867's finding: a function and its alias have one address (gcc's alias attribute; LLVM's alias).
   gcc -O0 alias.c && ./a.out prints "alias 42 1". On ci (bin/ci, C's crop) and llvmi's composed path, &f == &g is 0. */
#include <stdio.h>
int twice(int x) { return 2 * x; }
int dbl(int) __attribute__((alias("twice")));
int main(void) { printf("alias %d %d\n", dbl(21), &dbl == &twice); return 0; }
