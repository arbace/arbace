/* Our own writing: room.c's other side. */
#include <stdio.h>
typedef unsigned long ul; int pair(ul, ul), heaped(ul, int), rows(int), nest(int); long held(long, long, long, ul);
void fill(char *p, ul n, int c) { for (ul i = 0; i < n; i++) p[i] = c; } void show(const char *p, ul n) { for (ul i = 0; i < n; i++) putchar(p[i]); putchar('\n'); }
int nine(int a, int b, int c, int d, int e, int f, int g, int h, int i, ul j) { return a + b + c + d + e + f + g + h * i + (int) j; }
int main(void)
{
  long k1 = 11, k2 = 22, k3 = 33; for (int i = 0; i < 4; i++) { k1 += pair(i * 7 + 1, 20 - i); k2 += heaped(i * 100, i); k3 += rows(i + 3); }
  printf("%ld %ld %ld %d\n", k1, k2, k3, nest(5)); printf("%ld %ld\n", held(3, 5, 7, 33), held(-3, 1, 2, 1)); return 0;
}
