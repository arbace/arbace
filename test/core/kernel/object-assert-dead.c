/* Item 226's landing, the review of c8b6d83ef (its LOW 3; the review's rv-dead.c): an assertion true for every answer of
   __builtin_constant_p, inside `if (0) { ... }`. gcc removes the block and compiles the unit, and since sites judges every
   assertion (§15.55), where no path comes there is none for c2r either: it was refused before. Arbace's own, EPL-1.0. */
/* c2r-no-undef: bad */
/* c2r-mutant: sites */
void bad(void) __attribute__((__error__("bad")));
int dead(int a) { int k = 5; k = a; if (0) { if (1 || __builtin_constant_p(k)) bad(); } return k; }
