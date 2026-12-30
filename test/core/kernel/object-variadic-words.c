/* A structure read from `...` by an object's own variadic function (doc/core/SPEC.md §15.65): C passes one of a double in a vector register, and
   a pointer or another unit's call reaches the function as C's do. c2r's words, a hosted program's own convention, are not those, and VaList
   reads no structure: refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: in an object, which no read of VaList's gives as C passes it */
/* c2r-mutant: object-words */
struct half { double d; };
int twice(int n, ...) {
  __builtin_va_list ap;
  __builtin_va_start(ap, n);
  struct half h = __builtin_va_arg(ap, struct half);
  __builtin_va_end(ap);
  return n + (int)(h.d * 2);
}
