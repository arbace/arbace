/* object-value-label's calls, each step told */
#include <stdio.h>
int step(int what) { printf(" %d", what); return what; }
int over(int), twice(int), around(int), two(int);
#define P(e) do { int r; printf("%s:", #e); r = e; printf(" = %d\n", r); } while (0)
int main(void) {
  int i;
  for (i = 0; i < 5; i++) { P(over(i)); P(twice(i)); P(around(i)); P(two(i)); }
  return 0;
}
