/* Our own writing. */
#include <stdio.h>
int coins = 5, morning(int), evening(int), night(int), (*which(int))(int);
int missing(int a) { printf("missing %d\n", a); return a; }
int spin(int *p, int n) { int s = coins; for (int i = 0; i < n; i++) { s = s * 3 + p[i]; p[i] ^= i + 1; } return s % 1000; }
int main(void) {
  for (int i = -4; i < 40; i += 3) { int a = morning(i), b = evening(i), c = night(i); printf("%d %d %d %d %d\n", a, b, c, which(1)(i), coins); }
  return which(0) != 0; }
