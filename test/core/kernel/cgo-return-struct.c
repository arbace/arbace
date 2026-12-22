/* A return with no value in a function of one (queue 822's review L1), a program of bin/core-kernel cgo-sample: each run must
   equal ci's. `return;` in a function returning a value (K&R's implicit int: 920302-1; constraint-violating in C99, but
   taken by ci's checker): ci returns its zero, and so does the raiser. In a function returning a struct ci's `return;`
   gives its caller no struct (a caller using it faults at address 0), so h stays machine. A fall off the end of a function
   returning a struct whose value its caller never uses (defined C, 6.9.1p12) is plain: the raiser returns a variable
   declared zero at the function's start (Go has no zero expression of a struct: before the review a `(zero S)` outside a
   declaration crashed the raiser for the whole program, no function raised). A call of a function returning a struct as a
   statement is the call alone (a plain caller loaded the result of a machine callee that returned none: a fault at address
   0). The raiser's fault zero-ret (cgo-controls: return; in an int function returns 1) breaks it; its fault raise-throw (the
   struct's zero spelled (zero S), which repr/go's printer refuses) must leave fall machine by name, "the raiser failed",
   and the rest raised and run as ci's (cgo-controls' guard). */
#include <stdio.h>

struct S { int a; double d; };

static int f(int x) {
  int y = x * 7;
  if (x > 1)
    return;
  return y + 5;
}

static double g(int x) {
  if (x)
    return;
  return 2.5;
}

/* return; in a function returning a struct: machine (h(1)'s value used faults under ci at address 0) */
static struct S h(int x) {
  struct S s = {3, 4.5};
  if (x)
    return;
  return s;
}

/* a fall off the end of a function returning a struct, its value never used when it falls */
static struct S fall(int x) {
  struct S s = {3, 4.5};
  if (x)
    return s;
}

int main(void) {
  struct S t = h(0), u = fall(1);
  /* a struct's call as a statement: its result not loaded (h(1) gives none; nor does fall(0), machine under raise-throw) */
  h(1);
  fall(0);
  printf("%d %d %g %g\n", f(0), f(3), g(0), g(1));
  printf("%d %g %d %g\n", t.a, t.d, u.a, u.d);
  return 0;
}
