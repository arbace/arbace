/* Our own writing: flow-kept.c's other side: out writes every name it can. */
#include <stdio.h>
extern int seen, held; int far; extern unsigned char few;
int out(int n) { seen = far = held = n; few = n; return 1; }
int plain(int), other(int), unit(int), loop(int), after(int), block(int), again(int), row(int), two(int), bare(int), known(int);
int main(void) {
  for (int n = 0; n < 4; n += 3) printf("%d %d %d %d %d %d %d %d\n", plain(n), other(n), unit(n), loop(n), after(n), block(n), again(n), known(n));
  printf("%d %d %d\n", row(3), two(3), bare(3)); return 0;
}
