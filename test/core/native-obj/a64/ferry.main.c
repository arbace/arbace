/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
long toll(long), load(const long *, long), deck(long), landed(void), crossing(long), moored(long), tied(long, long);
long pier(long a) { return toll(a) * 3; }
int main(int n, char **v) {
  long q[20], a = n, b = n * 3, c = n * 5, d = n * 7, e = n * 11, f = n * 13;
  for (int i = 0; i < 20; i++) q[i] = i * 77 + n;
  /* what main holds over the calls, in registers a callee gives back */
  for (int i = 0; i < 5; i++) { a += load(q, i) ^ b; b += c + i; c ^= deck(i + d); d += e; e += toll(f) + tied(a, b); f ^= crossing(b) + moored(i); printf("%ld %ld %ld %ld %ld %ld\n", a, b, c, d, e, f); }
  printf("%ld\n", landed());
  return 0;
}
