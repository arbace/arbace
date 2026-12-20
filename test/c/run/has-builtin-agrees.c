/* ci-run verdict: exit 0. __has_builtin agrees with ci's builder (queue 854's fix round): a program that tests
   __has_builtin (NAME) before calling NAME takes the call where ci answers 1 and the fallback where it answers 0, and
   ci never answers 1 for a builtin its builder refuses (the program would be refused). ci's answers are gcc 15.2's
   (c/target/has.tsv, which bin/repr-c target oracle found equal to gcc's; gcc's names_builtin_p, gcc/c/c-decl.cc: 1 for
   every builtin function gcc declares), so the builder builds the builtins gcc answers 1 for:
   __builtin_extract_return_addr and __builtin_frob_return_addr (the address unchanged on x86-64), __builtin_ia32_pause
   (no effect on the program's state), __builtin_LINE (the call's line), __builtin__Exit (musl's _Exit);
   __builtin_complex (unguarded: gcc's keyword, which __has_builtin answers 0 for); __builtin_return too (the value
   __builtin_apply's block holds; not here: gnu23's __builtin_apply takes a void (*)(...), which ci's __builtin_apply
   does not build, SPEC §14). The names ci refuses answer 0 and take the fallback: one gcc has no builtin of
   (__builtin_frobnicate), and builtins ci has no implementation of (__builtin_roundeven: musl 1.2.6 has no roundeven;
   __builtin___memcpy_chk: musl has no __memcpy_chk), which gcc answers 1 for (has.tsv holds only the names the corpora
   probe, 0 for the rest): their fallbacks compute what the builtin does, so gcc's output is ci's. Not here:
   __builtin_has_attribute (gcc answers 1; its operand is an attribute, ci does not evaluate it: refused). gcc 15.2's
   run is owed to the oracle tier (bin/ci record-ref --corpus ci-run --only has-builtin-agrees.c). The program checks
   itself (abort on a difference), its output flushed before abort keeps every FAIL line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* a header's fallback under a __builtin_ name no compiler has, a static function of the unit's: the calls are its own (queue
   854's small round, F2: the builder called the external name, which nothing defines) */
#if !__has_builtin (__builtin_rotl7)
static inline unsigned __builtin_rotl7 (unsigned x, int n) { return x << n | x >> (32 - n); }
#endif

static int fails;

static void flag(const char *what, long got, long want) {
  printf("%-34s %ld\n", what, got);
  if (got != want) { printf("FAIL %s: want %ld\n", what, want); fails++; }
}

int
main (void)
{
  int x = 0;
  void *p = &x;
#if __has_builtin (__builtin_extract_return_addr)
  flag ("extract_return_addr (p) == p", __builtin_extract_return_addr (p) == p, 1);
#else
  flag ("extract_return_addr answers 0", 0, 1);
#endif
#if __has_builtin (__builtin_frob_return_addr)
  flag ("frob_return_addr (p) == p", __builtin_frob_return_addr (p) == p, 1);
#else
  flag ("frob_return_addr answers 0", 0, 1);
#endif
#if __has_builtin (__builtin_ia32_pause)
  __builtin_ia32_pause ();
  flag ("ia32_pause", 1, 1);
#else
  flag ("ia32_pause answers 0", 0, 1);
#endif
#if __has_builtin (__builtin_LINE)
  flag ("LINE == __LINE__", __builtin_LINE () == __LINE__, 1);
#else
  flag ("LINE answers 0", 0, 1);
#endif

  /* the names ci refuses answer 0 and take the fallback, which computes what the builtin would (gcc answers 1 for
     __builtin_roundeven and __builtin___memcpy_chk and calls them: the same output); a 1 from ci would have its builder
     refuse the program */
#if __has_builtin (__builtin_frobnicate)
  flag ("frobnicate", __builtin_frobnicate (1), -1);
#else
  flag ("frobnicate answers 0", 0, 0);
#endif
  volatile unsigned rx = 0x81000000u;
  flag ("the unit's own rotl7", __builtin_rotl7 (rx, 7), 0x80000040L);
  unsigned (*rp) (unsigned, int) = __builtin_rotl7;
  flag ("its address, called", rp (rx, 1), 0x02000001L);
  volatile double h = 2.5;
#if __has_builtin (__builtin_roundeven)
  double re = __builtin_roundeven (h);
#else
  double re = h - 0.5;
#endif
  flag ("roundeven (2.5)", (long) re, 2);
  char d[4], s[4] = "abc";
#if __has_builtin (__builtin___memcpy_chk)
  __builtin___memcpy_chk (d, s, 4, 4);
#else
  memcpy (d, s, 4);
#endif
  flag ("memcpy_chk's copy", strcmp (d, "abc"), 0);

  /* __builtin_complex (C11's CMPLX; arbace.cpp.lower writes it for a long double complex), refused by the builder before
     854's fix round; a keyword in gcc (RID_BUILTIN_COMPLEX), which names_builtin_p answers 0 for: unguarded */
  volatile long double re1 = 1.5L, im1 = -2.25L;
  _Complex long double z = __builtin_complex (re1, im1);
  flag ("complex: real 1.5 * 4", (long) (__real__ z * 4), 6);
  flag ("complex: imag -2.25 * 4", (long) (__imag__ z * 4), -9);
  _Complex double zd = __builtin_complex ((double) 3, (double) -0.5);
  flag ("complex double: imag -0.5 * 2", (long) (__imag__ zd * 2), -1);

  printf ("has-builtin-agrees: %d failing\n", fails);
  fflush (stdout);
#if __has_builtin (__builtin__Exit)
  __builtin__Exit (fails ? 1 : 0);
#endif
  if (fails) abort ();
  return 0;
}
