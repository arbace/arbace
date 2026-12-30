/* a64-own-init's calls */
#include <stdio.h>
int stack(int), loaded(int), ring(int);
int tally(const void *p, int n) { const int *v = p; int s = 0; for (int i = 0; i < n; i++) s = s * 3 + v[i]; return s; }
int main(void) { for (int n = 1; n < 9; n += 3) printf("%d %d %d\n", stack(n), loaded(n), ring(n)); return 0; }
