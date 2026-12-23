/* Item 226's landing, the review of c8b6d83ef (its HIGH; the review's rv-char.c): under -funsigned-char, (char)(200 | {0, 1})
   > 0 is true for every member, so gcc refuses the unit and c2r refuses it by name. At c8b6d83ef plain char was signed
   there, and the assertion folded away. The mutant assert-set-char-signed does the same. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails for every answer */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-set-char-signed */
#define ASSERT_NOT(c) do { extern void bad(void) __attribute__((__error__("bad"))); if (c) bad(); } while (0)
int c200(int a) { int k = 5; k = a; ASSERT_NOT((char)(200 | __builtin_constant_p(k)) > 0); return k; }
