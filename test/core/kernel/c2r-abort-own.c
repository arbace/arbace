/* Queue 875: the program's own static abort, no libc's: the panic handler and __builtin_abort end the program by musl's, through
 * c2r_rt::stop, and the program's calls reach its own (c2r-abort.c: the declared one). */
extern int printf(const char *, ...);

static int calls;

static void abort(void) { calls++; }

static int half(int x) {
  if (x > 5) __builtin_abort();
  return x / 2;
}

int main(void) {
  abort();
  int h = half(3);
  printf("%d %d\n", h, calls);
  return 0;
}
