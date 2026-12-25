/* What a body may hold that does nothing at run time, each in a function of its own: none sends its function to the machine rung
   (c2r-vla-params-1225; `static_assert` did). gcc 15.2's answers.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

static int asserts (int a) {
  static_assert (sizeof (int) == 4, "int");
  _Static_assert (sizeof (long) == 8);
  for (static_assert (1); a < 3; a++) { static_assert (2); }
  switch (a) { case 3: static_assert (sizeof a == 4); a++; break; default: static_assert (3); }
out:
  static_assert (4);
  if (a < 6) { a++; goto out; }
  return a;
}
static int empties (int a) {
  ;;
  if (a) ; else a = 1;
  while (a++ < 5) ;
  { }
  { ; }
  (void) 0; 0; a; (void) a;
  return a;
}
static int types (int a) {
  typedef int word;
  typedef typeof (a) same, *ref;
  enum { ONE = 1, TWO };
  enum named { THREE = 3 };
  struct pair { word x; same y; };
  struct open;
  union bits { int i; float f; } u = { .i = a };
  __extension__ typedef long long wide;
  struct pair p = { ONE, TWO };
  ref r = &p.x;
  return *r + p.y + THREE + u.i + (int) sizeof (wide);
}
int shared = 7;
static int externs (int a) {
  extern int shared;
  extern int puts (const char *);
  int types (int);
  register int k = shared;
  return a + k + types (1);
}
static int hints (int a) {
  [[maybe_unused]] int unused = 1;
  int old __attribute__ ((unused));
  switch (a) {
    case 1: a++; [[fallthrough]];
    case 2: a++; __attribute__ ((fallthrough));
    case 3: a++; break;
  }
  [[]];
  [[maybe_unused]] done:
  __extension__ a++;
  __extension__ ({ a += 2; });
#pragma GCC unroll 4
  for (int i = 0; i < 4; i++) a += i;
#pragma GCC ivdep
  for (int i = 0; i < 4; i++) a += i;
  _Pragma ("GCC diagnostic push") a++;
#pragma STDC FP_CONTRACT OFF
  return a;
}
static void last (int *a) {
  if (*a) goto end;
  *a = 9;
end:
}
int main (void) {
  if (shared) goto here;
here:;
  printf ("%d %d %d %d %d\n", asserts (0), empties (1), types (5), externs (2), hints (1));
  int v = 0; last (&v); last (&v); printf ("%d\n", v);
}
