/* Item 226's landing, the review of c8b6d83ef (the review's rv-bool.c): (_Bool)(256 | {0, 1}) is 1 for every member, so gcc
   refuses the unit and c2r refuses it by name. At c8b6d83ef the sets wrapped _Bool to 8 bits ({0, 1}) and refused it with
   another reason. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails for every answer */
/* c2r-no-undef: bad */
/* c2r-mutant: assert-undecided */
/* c2r-gcc-refuses: call to 'bad' declared with attribute error: bad */
void bad(void) __attribute__((__error__("bad")));
int b256(int a) { int k = 5; k = a; if ((_Bool)(256 | __builtin_constant_p(k))) bad(); return k; }
