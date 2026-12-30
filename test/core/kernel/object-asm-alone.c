/* kernel-survey-2-1226 (doc/core/SPEC.md §15.60): a unit without a function or an external object: a file-scope asm statement that makes a
   symbol, and a static marked `used` in a section. c2r had printed them, then called the unit partial and wrote nothing.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: empty-unit */
asm(".globl made_here\n\t.pushsection .rodata\n\t.balign 4\nmade_here:\n\t.long 1234\n\t.popsection");
static const int kept[2] __attribute__((used, section("kept_ints"))) = { 5, 6 };
