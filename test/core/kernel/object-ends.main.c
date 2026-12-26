/* object-ends.c's harness: each step told; a text that never leaves is stopped at the hundredth */
#include <stdio.h>
#include <stdlib.h>
static int calls;
int step(int what) { if (++calls == 100) { printf(" never left\n"); fflush(stdout); exit(3); } printf(" %d", what); return 1; }
int again(int), last(int), state(int);
#define P(e) do { int r; calls = 0; printf("%s:", #e); r = e; printf(" = %d\n", r); } while (0)
int main(void) {
  int i;
  for (i = 0; i < 4; i++) P(again(i));
  for (i = 0; i < 4; i++) P(last(i));
  for (i = 0; i < 4; i++) P(state(i));
  return 0;
}
