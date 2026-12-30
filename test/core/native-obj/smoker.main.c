/* Our own writing: smoker.c's other side. */
#include <stdio.h>
int autumn(int), spring(int), summer(int);
static int looks;
int seen(int n) { return ++looks * 2 + n; }
void weigh(unsigned char *p, int n) { for (int i = 0; i < 32; i++) p[i] = (unsigned char)(n * 7 + i); }
int main(void) { for (int n = 1; n < 6; n++) printf("%d %d %d\n", autumn(n), spring(n), summer(n)); return 0; }
