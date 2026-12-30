/* Item 226's landing, the review of c8b6d83ef (its HIGH; the review's rv-bool.c): a conversion to _Bool is != 0, never a
   wrap to 8 bits. (_Bool)(2 + 2 * {0, 1}) == 1 is true for every member, so gcc refuses the unit and c2r refuses it by name.
   At c8b6d83ef the sets took _Bool as a u8 ({2, 4} == 1 false) and folded the assertion away. The mutant
   assert-set-bool-wrap does the same. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails for every answer */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-set-bool-wrap */
/* c2r-gcc-refuses: call to 'bad' declared with attribute error: bad */
void bad(void) __attribute__((__error__("bad")));
int b2(int a) { int k = 5; k = a; if ((_Bool)(2 + 2 * __builtin_constant_p(k)) == 1) bad(); return k; }
