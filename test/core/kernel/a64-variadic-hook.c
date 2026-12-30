/* A pointer to a function that takes a va_list, for aarch64, whose va_list is a structure of 32 bytes that goes by its place's address (doc/core/SPEC.md §15.65): Rust's own type in the pointer's, for a list and for a pointer to one. Its harness calls through both. Arbace's own, EPL-1.0. */
/* c2r-text: Option<unsafe extern "C" fn(*mut i32, core::ffi::VaList) -> i32> */
/* c2r-text: Option<unsafe extern "C" fn(*mut core::ffi::VaList, i32) -> i32> */
/* c2r-mutant: fnp-va */
typedef __builtin_va_list va_list;
struct post { int (*all)(int *, va_list); int (*one)(va_list *, int); };
static int weigh(int *n, va_list bags) { int sum = 0; while (--*n >= 0) sum = sum * 2 + __builtin_va_arg(bags, int); return sum; }
static int pick(va_list *bags, int k) { return __builtin_va_arg(*bags, int) * k; }
void open_post(struct post *p) { p->all = weigh; p->one = pick; }
int sorted(struct post *p, int n, ...) {
  va_list bags; int first, rest;
  __builtin_va_start(bags, n);
  first = p->one(&bags, 100);
  n--;
  rest = p->all(&n, bags);
  __builtin_va_end(bags);
  return first + rest;
}
