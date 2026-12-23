/* Item 226's landing, the review of c8b6d83ef (its HIGH; the review's rv-char.c): plain char follows the unit's signedness,
   -funsigned-char here as in the kernel. (char)(200 | {0, 1}) < 0 is false for every member, so gcc compiles the unit and
   c2r folds the assertion away. At c8b6d83ef the sets took plain char as signed (*p* unbound where sure-asserts runs) and
   refused it. The mutant assert-set-char-signed does the same. Arbace's own, EPL-1.0. */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-set-char-signed */
#define ASSERT_NOT(c) do { extern void bad(void) __attribute__((__error__("bad"))); if (c) bad(); } while (0)
int c200n(int a) { int k = 5; k = a; ASSERT_NOT((char)(200 | __builtin_constant_p(k)) < 0); return k; }
