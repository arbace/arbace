/* A name the assembler's own macro builds of its parameter (doc/core/SPEC.md §15.40) is spelled nowhere in the text, so the text is read
   whole. A macro whose parameters each stand alone builds none (object-reach-param.c). Arbace's own, EPL-1.0. */
/* c2r-whole: a name an assembler's macro builds */
/* c2r-mutant: reach-paste */
static int unneeded(int x) { return x - 1; }
__asm__(".macro cell n\n.globl cell_\\n\n.balign 4\ncell_\\n:\n.long \\n\n.endm\n.pushsection .data\ncell 7\ncell 9\n.popsection\n.purgem cell");
extern int cell_7, cell_9;
int cells(void) { return cell_7 * 10 + cell_9; }
