/* Our own writing: flood.c's other side. */
#include <stdio.h>
typedef unsigned long size_t; struct basin { long water[40]; };
int pour(char *, int, size_t), fill(int), step(char *); char *top(char *, unsigned char, int); long drain(struct basin *);
int depth(const char *p, size_t n) { int s = 0; for (size_t i = 0; i < n; i++) s = s * 3 + (unsigned char)p[i]; return s; }
static char room[400]; static struct basin b;
int main(void) {
  for (int n = 0; n < 40; n += 13) printf("%d ", pour(room + n, 260 + n, n)); printf("%d\n", depth(room, 400));
  printf("%d ", (int)(top(room, 7, 99) - room)); printf("%d %d\n", depth(room, 400), (int)(top(room, 1, 0) - room)); printf("%d %ld %d\n", fill(77), drain(&b), depth((char *)&b, sizeof b));
  printf("%d ", step(room)); printf("%d\n", depth(room, 100)); return 0; }
