/* The harness of object-fasm.c: the section's entries called in order. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct step { int (*f)(int); const long *w; };
extern const struct step __start_step_list[], __stop_step_list[];
int through(int);
void copied(char *);
static int steps(int v) {
  for (const struct step *s = __start_step_list; s < __stop_step_list; s++) v = s->f(v) + (s->w ? *s->w : 0);
  return v;
}
int main(void) {
  char b[12];
  copied(b);
  printf("%d %d %d %d %s\n", (int)(__stop_step_list - __start_step_list), steps(1), steps(40), through(7), b);
  return 0;
}
