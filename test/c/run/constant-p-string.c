/* ci-run verdict: exit 0. __builtin_constant_p of a string literal's address (queue 817's review, M5; doc/core/SPEC.md §15.3):
   1, as gcc's front end folds it at every level, -O0 included (gcc 15.2's fold_builtin_constant_p, gcc/builtins.cc:9145-9187:
   after STRIP_NOPS, an ADDR_EXPR of a STRING_CST or of an ARRAY_REF of one at index zero, lines 9156-9163); a pointer
   expression past it, another object's address, a side effect and a non-constant 0 (lines 9172-9178); constants 1 (lines
   9152-9155). Checks itself: a FAIL line and SIGABRT on a wrong answer. The kernel's trace_puts and trace_printk choose their
   arm this way. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>

static int bad;
static int g;

static void want(const char *what, int got, int expect) {
  if (got != expect) {
    printf("FAIL %s: %d, want %d\n", what, got, expect);
    bad++;
  }
}

int main(void) {
  int x = 5;
  want("\"abc\"", __builtin_constant_p("abc"), 1);
  want("&\"abc\"[0]", __builtin_constant_p(&"abc"[0]), 1);
  want("(char *)\"abc\"", __builtin_constant_p((char *)"abc"), 1);
  want("(const void *)\"abc\"", __builtin_constant_p((const void *)"abc"), 1);
  want("(long)\"abc\"", __builtin_constant_p((long)"abc"), 1);
  want("\"abc\" + 1", __builtin_constant_p("abc" + 1), 0);
  want("&\"abc\"[1]", __builtin_constant_p(&"abc"[1]), 0);
  want("(int){5}", __builtin_constant_p((int){5}), 0);
  want("1.5", __builtin_constant_p(1.5), 1);
  want("(void *)0", __builtin_constant_p((void *)0), 1);
  want("&g", __builtin_constant_p(&g), 0);
  want("x++", __builtin_constant_p(x++), 0);
  want("x", x, 5);
  enum { E = __builtin_constant_p("in an enumerator") };
  want("enumerator", E, 1);
  if (bad) abort();
  printf("constant-p-string: ok\n");
  return 0;
}
