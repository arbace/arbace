/* K3's c2r, the C shim's conditions (queue 817's review, L5, M2 and M6; doc/core/SPEC.md §15.12): each function below holds an
   asm statement a C shim cannot take whole, its reason naming the condition: a call of a function of the unit not shimmed
   (calls_plain), its address taken (taken: by main's pointer), a function named by address (names_fn), a file-scope object
   named (names_obj), variadic (vararg), an aggregate parameter by value (by_value: the route's extern ABI); main holding one.
   Since queue 865 (§15.18) such a function keeps its Rust and its asm statement alone is outlined into the shim when each
   operand is a name: calls_plain, taken, names_fn, vararg and main; names_obj's object g, internal, is the shim's (865-D5),
   so the shim holds names_obj whole; by_value's operand is an expression, so it stays refused, both reasons named; typed's
   operand is declared by typeof (the kernel's percpu locals), whose type the shim may not declare: refused, not yet.
   Item 480: since K3-S7 (§15.19 item 10) an operand that is an expression of names is the shim's to evaluate, each name
   `*c2r_pI`, so by_value's statement is outlined too (`"0" ((*c2r_p1).x * (*c2r_p1).x + ...)`, p by address): typed
   alone refused. This program never runs, so by_value's outlined statement is run in c2r-asm-outline-by-value.c.
   Expected: refused c2r-asm.
   c2r-expect: typed c2r-asm the asm operand r of a type naming the object g: not yet outlined
   Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>

struct pt { double x, y; };
static double g = 2.0;

static double plain(double v) { return v + 1.0; }

static double calls_plain(double v) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return plain(r);
}

static double taken(double v) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return r;
}

static double names_fn(double v) {
  double (*f)(double) = plain;
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return f(r);
}

static double names_obj(double v) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(v * g));
  return r;
}

static double vararg(int n, ...) {
  va_list ap;
  va_start(ap, n);
  double v = va_arg(ap, double), r;
  va_end(ap);
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return r + n;
}

static double by_value(struct pt p) {
  double r;
  __asm__("fsqrt" : "=t"(r) : "0"(p.x * p.x + p.y * p.y));
  return r;
}

static double typed(double v) {
  __typeof__(g) r;
  __asm__("fsqrt" : "=t"(r) : "0"(v));
  return plain(r);
}

int main(void) {
  double (*fp)(double) = taken;
  struct pt p = { 3.0, 4.0 };
  double q = 81.0, r;
  __asm__("fsqrt" : "=t"(r) : "0"(q));
  printf("%.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f\n", calls_plain(16.0), fp(9.0), names_fn(4.0), names_obj(8.0), vararg(1, 25.0),
         by_value(p), r, typed(36.0));
  return 0;
}
