/* Our own writing: hosted-spill.c's other side. */
#include <stdio.h>
int few(void), runs(double), single(float), wider(long double), plain(long long, unsigned char, _Bool), sized(double, int), longest(int);
int seen(const void *p, int n) { const unsigned char *b = p; int s = 0; for (int i = 0; i < n; i++) s = (s * 7 + b[i]) % 100003; printf("%d..%d ", b[0], b[n - 1]); return s; }
int main(void) {
  printf("%d\n", few()); for (int i = -5; i < 6; i++) { printf("%d ", runs(i * 60.75)); printf("%d ", single(i * 1.5f)); printf("%d ", wider(i * 77.0L)); printf("%d %d\n", plain(i * 0x100000003LL, i, i), sized(i * -20.5, 40 + i)); } for (int i = -3; i < 4; i++) printf("%d\n", longest(i * 23333 + 1)); return 0; }
