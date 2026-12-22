/* Queue 883 (875's review, finding 4; doc/core/SPEC.md §15.3): the review's program. The program defines abort, a function of
   external linkage that returns: an identifier the library reserves (C17 7.1.3), its definition undefined. C's link gives the
   program's abort to every call of abort, __builtin_abort's among them (ci's run prints x and returns 0), where c2r's Rust
   ends the program by c2r_rt's stop, `-> !`, which calls abort by its symbol. Refused by name (c2r-sample reads this line):
   c2r-expect: (abort) c2r-reserved abort defined, a function of external linkage
   Arbace's own, EPL-1.0. */
int puts(const char *);

void abort(void) { puts("x"); }

int main(void) {
  __builtin_abort();
  return 0;
}
