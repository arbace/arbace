/* Names an assembler's macro builds that no C can have (doc/core/SPEC.md §15.40): a local label, `.Lrow_\n`, defined and jumped to, and in
   macros that nobody calls the registers of another machine, `v\n\().16b` and what its `str` stores. The text is cut all the same, and what the
   macro's call names as it stands is kept. Arbace's own, EPL-1.0. */
/* c2r-reached: 5 */
/* c2r-mutant: reach-dotted */
/* c2r-mutant: reach-moved */
static int unneeded(int x) { return x - 1; }
int row_3(int x) { return x * 3; }
__asm__(".macro spill n\nstr q\\n, [x0, 16]\nldr\tz\\n , [x0]\n.endm\n.macro clear n\nmovi v\\n\\().16b, 0\n.endm\n.purgem spill\n.purgem clear");
__asm__(".macro rows from, to\n.balign 4\n.Lrow_\\from:\n.long .Lend_\\to - .Lrow_\\from\n.long \\from, \\to\n.Lend_\\to:\n.endm\n"
        ".pushsection .rodata\n.globl table\ntable:\nrows 3, 5\nrows 8, 13\n.popsection\n.purgem rows");
extern const int table[6];
int sum(void) { int s = 0; for (int i = 0; i < 6; i++) s = s * 7 + table[i]; return s; }
