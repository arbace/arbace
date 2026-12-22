/* Queue 875 (doc/core/SPEC.md §15.3): abort declared without noreturn, as gcc's own testsuite declares it: the Rust's
 * `fn abort();` returns (), so neither the panic handler (`-> !`) nor __builtin_abort where a value is wanted may call it:
 * rustc's E0308 (after-tag 225). c2r's own calls go through c2r_rt::stop, whose extern block is its own. `here`'s local takes
 * the name too. c2r-abort-own.c: the program's own abort. */
extern void abort(void);
extern int printf(const char *, ...);

static int clamp(int x) {
  if (x > 5) abort();
  return x;
}

static int half(int x) {
  if (x < 5) return x / 2;
  __builtin_abort();
}

static int here(int x) {
  int abort = x + 1;
  if (x > 5) __builtin_abort();
  return abort;
}

int main(void) {
  printf("%d %d %d\n", clamp(3), half(3), here(3));
  return 0;
}
