/* object-case-within's calls, each step told */
#include <stdio.h>
void step(int what) { printf(" %d", what); }
int in_arm(int), in_branch(int), in_loop(int);
#define P(e) do { int r; printf("%s:", #e); r = e; printf(" = %d\n", r); } while (0)
int main(void) {
  int i;
  for (i = 0; i < 6; i++) P(in_arm(i));
  for (i = 0; i < 5; i++) P(in_branch(i));
  for (i = 0; i < 4; i++) P(in_loop(i));
  return 0;
}
