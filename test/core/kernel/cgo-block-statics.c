/* Block-scope statics no Go variable holds, taken plain (doc/core/SPEC.md §14.13, CR4b-Q27; queue task 863), a program of
   bin/core-kernel cgo-sample: each run must equal ci's. A static of a function whose address is taken, an array of one decayed,
   a type of no Go value or an initializer of addresses stays the program's static in crt's memory, as a file-scope one does,
   initialized by the loader; any other is still a Go variable. Left to cf2g before 863 ("an address-taken local", "a
   block-scope static of no constant initializer"). Also a function's address by & (it had to decay). The raiser's fault
   block-static (the static beside it) breaks it (cgo-controls). */
#include <stdio.h>

union M { int i[3]; char s[12]; };

static int add(int *p, int v) { return *p += v; }

static int counter(int v) { static int n = 5; static int m; m++; return add(&n, v) * 10 + m; }
static int table(int i) { static int t[4] = {2, 3, 5, 7}; int *p = t; p[i]++; return p[i] * 100 + t[0] + t[3]; }
static const char *name(int i) { static const char *const names[] = {"one", "two", "three"}; return names[i]; }
static int mixed(int k) { static union M u = {{1, 2}}; u.i[2] += k; return u.i[0] + u.i[1] + u.i[2] + u.s[8]; }
/* two statics of one name in two blocks */
static int twice(int k) {
  int s = 0;
  { static int x = 3; s += add(&x, k); }
  { static int x = 40; s += add(&x, k); }
  return s;
}
static int twiceof(int (*f)(int), int v) { return (*f)(v) + f(v); }

int main(void) {
  printf("%d %d\n", counter(1), counter(2));
  printf("%d %d %s %s\n", table(1), table(1), name(0), name(2));
  printf("%d %d %d %d\n", mixed(4), mixed(5), twice(1), twice(2));
  printf("%d\n", twiceof(&twice, 3));
  return 0;
}
