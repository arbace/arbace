/* ci-run verdict: exit 0. __builtin_return (queue 854's fix round; gcc's "Constructing Function Calls"): a function forwards its
   call with __builtin_apply_args and __builtin_apply, then returns the value the result block holds, at its own return type:
   an INTEGER class at 0, an SSE one at 16 (arbace.c.build's builtin-return; SPEC section 14). The casts keep each callee's
   prototype, which ci's __builtin_apply reads; gcc's parameter is void (*) (...), hence the pragma. gcc 15.2's run is owed
   to the oracle tier (bin/ci record-ref --corpus ci-run --only builtin-return.c). */
#pragma GCC diagnostic ignored "-Wincompatible-pointer-types"
#include <stdio.h>

static int bad;
#define CK(name, c) do { if (!(c)) { bad++; printf ("FAIL %s\n", name); } } while (0)

static double mul (double a, double b) { return a * b; }
static float mulf (float a, float b) { return a * b; }
static long add (long a, long b) { return a + b; }
static int subi (int a, int b) { return a - b; }
static signed char low (int a) { return (signed char) a; }
static double mix (long a, double b, int c, double d) { return a * b + c * d; }
static char *skip (char *s, int n) { return s + n; }

#define FWD(type, name, params, proto, callee) \
  static type name params { \
    void *args = __builtin_apply_args (); \
    void *r = __builtin_apply ((type (*) proto) callee, args, 64); \
    __builtin_return (r); \
  }
FWD (double, fwd_mul, (double a, double b), (double, double), mul)
FWD (float, fwd_mulf, (float a, float b), (float, float), mulf)
FWD (long, fwd_add, (long a, long b), (long, long), add)
FWD (int, fwd_subi, (int a, int b), (int, int), subi)
FWD (signed char, fwd_low, (int a), (int), low)
FWD (double, fwd_mix, (long a, double b, int c, double d), (long, double, int, double), mix)
FWD (char *, fwd_skip, (char *s, int n), (char *, int), skip)

/* under a condition, the statement after it not reached when it returns */
static long some (long a, long b) {
  void *args = __builtin_apply_args ();
  if (a > 0)
    __builtin_return (__builtin_apply ((long (*) (long, long)) add, args, 64));
  return -1;
}

static int after;
static void nothing (int x) { void *a = __builtin_apply_args (); if (x) __builtin_return (a); after++; }

int main (void) {
  char s[] = "abc";
  CK ("double", fwd_mul (2.5, 4.0) == 10.0);
  CK ("float", fwd_mulf (1.5f, -2.0f) == -3.0f);
  CK ("long", fwd_add (1L << 40, 2) == (1L << 40) + 2);
  CK ("int", fwd_subi (2, 5) == -3);
  CK ("signed char", fwd_low (0x1ff) == -1);
  CK ("mixed", fwd_mix (3, 0.5, 2, 0.25) == 2.0);
  CK ("pointer", fwd_skip (s, 2) == s + 2);
  CK ("conditional, taken", some (40, 2) == 42);
  CK ("conditional, not taken", some (-40, 2) == -1);
  nothing (1); CK ("void, returned", after == 0);
  nothing (0); CK ("void, fell through", after == 1);
  puts (bad ? "BAD" : "done");
  return bad != 0;
}
