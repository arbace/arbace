/* Our own writing. */
#include <stdio.h>
struct pair { long a, b; };
int next(int *c) { return ++*c; } int add3(int a, int b, int c) { return a * 100 + b * 10 + c; }
int halt(const char *, const char *, int); int out(int *, int), back(int *, int), loops(const int *, int), turns(int); struct pair made(int);
int main(void) {
  int c = 0, v[] = { 1, -4, 3, 5, 8, 0, 99, 7 }; struct pair p = made(0), q = made(4);
  static const char road[] = "a.S.b==S=c..";
  for (int from = 0; from < 12; from++) printf("%d %d ", halt(road, "", from), halt(road, "cb", from)); printf("\n");
  for (int k = 2; k < 6; k++) { int r = out(&c, k); printf("%d %d ", r, c); } printf("\n");
  for (int k = 0; k < 8; k++) { int r = back(&c, k); printf("%d %d ", r, c); } printf("\n");
  printf("%d %d %d %d\n", loops(v, 8), loops(v, 5), turns(0), turns(3)); printf("%ld %ld %ld %ld\n", p.a, p.b, q.a, q.b);
}
