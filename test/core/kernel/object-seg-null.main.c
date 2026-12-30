#include <stdio.h>
#include <sys/syscall.h>
#include <unistd.h>
typedef unsigned long ul;
struct pt { int x; short y; signed char z; struct { int in[2]; }; };
int near(void); int near_in(int); int null(int *); int null_part(struct pt *); void null_put(struct pt *, int); ul self(void);
int main(void) {
  static struct pt at[2] = { { 21, 301, 5, { { 6, 7 } } }, { 22, 302, 8, { { 9, 4 } } } };
  if (syscall(SYS_arch_prctl, 0x1001, at)) { puts("arch_prctl"); return 1; }
  printf("%d %d %d", near(), near_in(0), near_in(1));
  printf(" %d %d", null(0), null((int *) sizeof *at));
  printf(" %d %d", null_part(0), null_part((struct pt *) sizeof *at));
  null_put(0, 30); null_put((struct pt *) sizeof *at, 40);
  ul me = self();
  printf(" %d %d %d %d %d\n", at[0].x, at[0].z, at[1].x, at[1].z, me && *(ul *) me == me);
  return 0;
}
