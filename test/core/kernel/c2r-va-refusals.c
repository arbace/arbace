/* What c2r still refuses of va_list (queue 818, 818-D4 and D5), each function classed c2r-va by its construct: va_start
   through a `va_list *` (an assignment through the pointer drops the VaList there), a va_list in a structure, in a static
   (Rust's VaList is no `void *` object: its layout is the target's va_list), va_copy into a va_list behind a pointer (va_copy
   is a store: 818's review, M1), and a va_list stored into an array of va_list (va_arg of char, short and float left it at
   queue 864: c2r-va-narrow.c). Each function's reason is pinned (c2r-sample reads these lines, 818's review M2):
   c2r-expect: pointed c2r-va va_start of a va_list behind a pointer
   c2r-expect: held c2r-va va_start of a va_list not an own object
   c2r-expect: statik c2r-va va_start of a va_list not an own object
   c2r-expect: copied c2r-va a va_list stored behind a pointer
   c2r-expect: arrayed c2r-va a va_list stored into an object that holds no VaList */
#include <stdarg.h>
#include <stdio.h>

struct holder { va_list ap; };
static va_list kept;

static int pointed(int n, ...) {
  va_list ap, *p = &ap;
  va_start(*p, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(*p, int);
  va_end(*p);
  return s;
}
static int held(int n, ...) {
  struct holder h;
  va_start(h.ap, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(h.ap, int);
  va_end(h.ap);
  return s;
}
static int statik(int n, ...) {
  va_start(kept, n);
  int s = 0;
  for (int i = 0; i < n; i++) s += va_arg(kept, int);
  va_end(kept);
  return s;
}
static int copied(int n, ...) {
  va_list ap, bp, *q = &bp;
  va_start(ap, n);
  va_copy(*q, ap);
  int s = va_arg(bp, int);
  va_end(bp);
  va_end(ap);
  return s;
}
static int arrayed(int n, ...) {
  va_list ap, arr[2];
  va_start(ap, n);
  va_copy(arr[0], ap);
  int s = va_arg(ap, int);
  va_end(arr[0]);
  va_end(ap);
  return s;
}

int main(void) {
  printf("%d %d %d %d %d\n", pointed(2, 1, 2), held(2, 3, 4), statik(2, 5, 6), copied(1, 8), arrayed(1, 9));
  return 0;
}
