/* An assembler's macro whose parameters each stand alone (doc/core/SPEC.md §15.40): every name it writes is spelled in its call, so the
   text is cut, and what the call names is kept. Arbace's own, EPL-1.0. */
/* c2r-reached: 4 */
static int unneeded(int x) { return x - 1; }
int step(int x);
__asm__(".macro refer what:req\n.balign 8\n.quad \\what\n.endm\n.pushsection .data\n.balign 8\n.globl steps\nsteps:\nrefer step\n.popsection\n.purgem refer");
extern int (*steps)(int);
int stepped(int x) { return steps(x); }
