/* The harness of c2r-attrs-c23.c (item 226): calls the TU's attributed functions by their declarations; the attributes'
   effects are the object's, judged apart from the run (c2r_attrs_bad). Arbace's own, EPL-1.0. */
#include <stdio.h>
int c23_init(void);
int c23_run(int x);
int c23_hook(int x);
int paren_hook(int x);
int main(void) {
  printf("%d %d %d %d\n", c23_init(), c23_run(5), c23_hook(-1), paren_hook(2));
  return 0;
}
