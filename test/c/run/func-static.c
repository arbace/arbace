/* ci-run verdict: exit 0. __func__ in a block-scope static's initializer (queue 826, after-tag 41): `static const char *sp =
   __func__;` threw a NullPointerException in ci's builder (the static's initializer was built without the function's name);
   gcc accepts it (C11 6.4.2.2p1: __func__ is declared at the start of each function body as `static const char __func__[]`,
   an object of static storage whose address is an address constant). Expected values: the function's own name, as
   6.4.2.2p1 and EXAMPLE (p3) give it. gcc's run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only
   func-static.c). The program checks itself (abort on a difference), its output flushed first. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails;
#define IS(x, s) do { printf("%s: %s\n", #x, (x)); if (strcmp((x), (s))) { printf("FAIL %s: %s, want %s\n", #x, (x), (s)); fails++; } } while (0)
static const char *first(void) {
  static const char *sp = __func__;
  return sp;
}
static const char *second(int k) {
  /* the same name every call; an array of them, and a pointer into it */
  static const char *names[2] = { __func__, __func__ + 1 };
  static const char *const *pp = &names[1];
  return k ? *pp : names[0];
}
static size_t third(void) {
  static const char *sp = __func__;
  static size_t n = sizeof __func__;
  return n + (sp == __func__);
}
int main(void) {
  static const char *sp = __func__;
  IS(sp, "main");
  IS(first(), "first");
  IS(second(0), "second");
  IS(second(1), "econd");
  printf("third: %zu\n", third());
  if (third() != 7) { printf("FAIL third(): %zu, want 7\n", third()); fails++; }
  printf("func-static: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
