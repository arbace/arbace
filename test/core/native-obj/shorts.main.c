#include <stdio.h>
static int calls; int seen(int x) { calls = calls * 3 + x + 1; return (x & 1) != 0; }
int and2(int, int), or2(int, int), not_and(int, int), not_or(int, int), mixed(int, int, int), deep(int, int, int), while_and(int, int), for_or(int, int), do_and(int), choice(int, int), value(int, int), kept(int, int); long pointers(long *, long);
int main(void) { static const int v[] = { -3, -1, 0, 1, 2, 3, 7, 8, 9, 12 }; const int n = sizeof v / sizeof *v; unsigned sum = 0;
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { int a = v[i], b = v[j]; calls = 0;
    printf("%d%d%d%d %d %d %d %d %d", and2(a, b), or2(a, b), not_and(a, b), not_or(a, b), while_and(a, b), for_or(a, b), choice(a, b), value(a, b), kept(a, b));
    for (int k = 0; k < n; k++) sum = sum * 31 + mixed(a, b, v[k]) * 7 + deep(a, b, v[k]);
    printf(" %u %d\n", sum, calls); }
  long s[] = { 1, 2, 3, 0, 4, 9, 1 }; for (int i = 0; i < 7; i++) printf("%d %ld %ld ", do_and(v[i]), pointers(s + i, 7 - i), pointers(0, i)); printf("\n"); return 0; }
