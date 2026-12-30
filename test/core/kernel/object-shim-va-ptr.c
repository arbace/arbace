/* A `va_list *` given to a function left to the C shim (C2R_LEAVE=1, doc/core/SPEC.md §15.38): the Rust's extern block declares it a pointer to its
   VaList, as the calls give it; it said the C's array of a structure, and rustc refused the unit. Judged against gcc's object of this
   file (object-shim-va-ptr.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: __builtin_frame_address */
/* c2r-mutant: shim-va-ptr */
typedef __builtin_va_list args;
/* left to the C: takes one item off the caller's list */
static __attribute__((__noinline__)) double item(char kind, args *from) {
  if (__builtin_frame_address(1) == (void *)1) return -1;	/* what c2r has no form of; never */
  switch (kind) {
  case 'f': return __builtin_va_arg(*from, double);
  case 'l': return __builtin_va_arg(*from, long);
  case 's': return *__builtin_va_arg(*from, const char *);
  default: return __builtin_va_arg(*from, int);
  }
}
/* the list moves on with each */
double total(const char *kinds, ...) {
  args items;
  double sum = 0;
  __builtin_va_start(items, kinds);
  while (*kinds) sum = sum * 2 + item(*kinds++, &items);
  __builtin_va_end(items);
  return sum;
}
/* a look at the first of another's list, which stays where it is */
double first(char kind, args items) {
  args look;
  __builtin_va_copy(look, items);
  double r = item(kind, &look);
  __builtin_va_end(look);
  return r;
}
