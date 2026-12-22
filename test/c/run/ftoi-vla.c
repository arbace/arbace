/* ci-run verdict: exit 0. A floating constant converted to an integer type out of range in a block's array size: not an
   integer constant, so the array is variable-length, its size converted at run time (queue 814, review 814's H1; doc/c/
   SPEC.md §13.1). gcc 15.2 folds the size with -ftrapping-math on (gcc/c/c-decl.cc:7361, c_fully_fold (size, false, ...)),
   fold_convert_const_int_from_real gives no constant for an overflow (gcc/fold-const.cc:2274-2276), and a size that is no
   INTEGER_CST in a block makes the array variable-length (gcc/c/c-decl.cc:7409-7416); the conversion runs, x86-64's table
   (§13.1). Until queue 814 the checker folded it modulo 2^w, a constant size. The expected values are read from gcc's source
   at its pin, not measured: gcc's run of this program is owed to the oracle tier. Checks itself: a difference prints BAD and
   returns 1. */
#include <stdio.h>
static int bad;
static void row(const char *what, unsigned long got, unsigned long want) {
  printf("%s %lu%s\n", what, got, got == want ? "" : " BAD");
  if (got != want) bad++;
}
int main(void) {
  /* (unsigned char)5000000007.0: a 32-bit conversion (SSE's column), its indefinite value's low 8 bits 0 (modulo 2^8: 7) */
  char v1[(unsigned char)5000000007.0 + 1];
  /* (unsigned short)1e10L: fistp to 32 bits (x87's column), the indefinite value's low 16 bits 0 (modulo 2^16: 58368) */
  char v2[(unsigned short)1e10L + 3];
  /* (unsigned char)300.0 is in a 32-bit conversion's range: 300, its low 8 bits 44 */
  char v3[(unsigned char)300.0];
  row("sizeof v1", sizeof v1, 1);
  row("sizeof v2", sizeof v2, 3);
  row("sizeof v3", sizeof v3, 44);
  return bad ? 1 : 0;
}
