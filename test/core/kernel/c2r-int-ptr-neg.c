/* A negative integer constant converted to a pointer (queue 864: c2r printed `-1 as usize`, which rustc and rust-front type
   as a usize literal, E0600: the mirror's loop-2f and loop-2g, `p != (char *)-1`); the constant now carries its type,
   `-1i32 as usize`. Control ptr-neg-lit: the bare literal, refused by the types judge. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdint.h>

typedef void (*fn)(void);

int main(void) {
  char buf[4];
  char *p = buf;
  char *m = (char *)-1;
  long *q = (long *)-8L;
  fn f = (fn)-16;
  printf("%d %d %d\n", p != (char *)-1, m == (char *)-1, (uintptr_t)q == (uintptr_t)-8);
  printf("%lx %lx %d\n", (unsigned long)(uintptr_t)m, (unsigned long)(uintptr_t)(char *)-2, f != 0);
  return 0;
}
