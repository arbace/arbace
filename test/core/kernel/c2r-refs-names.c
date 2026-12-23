// A C program's own Option, Some and None beside a null-able parameter's (SPEC.md §15.7.2). From the review of refs-rust-1222.
// c2r-ref: value.o ref null
// c2r-ref: Some.p ref-mut null
// c2r-ref: local.p ref-mut null
#include <stdio.h>
struct Option { int x; };
typedef struct Option Option;
static int None = 4;
static int Some(int *p) { if (!p) return 3; return ++*p; }
static int value(const Option *o) { return o ? o->x : None; }
static int local(int *p, int k) { int None = k, Option = 2; if (!p) return None; *p = None * Option; return *p; }
static int core(int *p) { int Some = 5; return local(p, Some) + local(0, Some); }
int main(void) {
  Option o = {5}; int x = 1;
  printf("%d %d %d %d\n", value(&o), value(0), Some(&x), Some(0));
  printf("%d %d %d\n", local(&x, 3), core(&x), x);
  return 0;
}
