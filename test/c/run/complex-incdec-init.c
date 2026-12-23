/* ci-run verdict: exit 0. A complex integer's ++ and -- whose value initializes a declaration (c2r-incdec-1222): ci's builder
   threw "nth not supported on this type: Long" on `_Complex int b = ++i;` from c-volatile-1222 (84e7f3c3d7) on, whose
   copied-from (build.ae) took the initializer's node apart as a volatile object's copy before asking its shape; the run
   corpus's light list had no complex ++ (test/core/kernel/c2r-complex-incdec.c, in c2r-sample alone, saw it). The values are
   gcc 15.2's at -O0 and -O2 (that fixture's head, the main host 2026-12-21: "int 0 2 2 1 1", "int 2 0 0 1"; GNU C's ++ of a
   complex steps its real part), prefix and postfix, int and unsigned char parts, as initializers and as plain values. The
   program checks itself (abort on a difference) and prints its lines, owed to the oracle tier (bin/ci record-ref --corpus
   ci-run --only complex-incdec-init.c). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>

static int bad;
static void want(const char *what, long re, long im, long wre, long wim) {
  printf("%s %ld %ld\n", what, re, im);
  if (re != wre || im != wim) { printf("FAIL %s: want %ld %ld\n", what, wre, wim); bad = 1; }
}

int main(void) {
  _Complex int i = 0 + 1i;
  _Complex int a = i++;
  _Complex int b = ++i;
  want("a", __real__ a, __imag__ a, 0, 1);
  want("b", __real__ b, __imag__ b, 2, 1);
  _Complex int c = i--;
  _Complex int d = --i;
  want("c", __real__ c, __imag__ c, 2, 1);
  want("d", __real__ d, __imag__ d, 0, 1);
  _Complex unsigned char u = 255 + 1i;
  _Complex unsigned char v = ++u, w = u--;
  want("v", __real__ v, __imag__ v, 0, 1);
  want("w", __real__ w, __imag__ w, 0, 1);
  want("u", __real__ u, __imag__ u, 255, 1);
  _Complex int arr[2] = { ++i, 5 };
  want("arr0", __real__ arr[0], __imag__ arr[0], 1, 1);
  want("arr1", __real__ arr[1], __imag__ arr[1], 5, 0);
  want("i", __real__ i, __imag__ i, 1, 1);
  fflush(stdout);
  if (bad) abort();
  return 0;
}
