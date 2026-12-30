/* A macro of the assembler's that builds a local label and beside it a name C has (doc/core/SPEC.md §15.40): the label's excuse is not the
   other's, and the text is read whole. The names built here are external functions': a static one marked `used` has Rust's mangled symbol and calling
   convention still, and the program does not link (doc/core/LIMITS.md). Arbace's own, EPL-1.0. */
/* c2r-whole: a name an assembler's macro builds */
/* c2r-mutant: reach-any */
static int unneeded(int x) { return x - 1; }
int lamp_red(void) { return 41; }
int lamp_blue(void) { return 59; }
__asm__(".macro lamp hue\n.balign 8\n.Lat_\\hue: .quad lamp_\\hue\n.quad .Lat_\\hue\n.endm\n.pushsection .data.rel.ro, \"aw\"\n.balign 8\n.globl lamps\nlamps:\nlamp red\nlamp blue\n.popsection\n.purgem lamp");
extern struct { int (*glow)(void); const void *at; } lamps[2];
int glow(int i) { return lamps[i].glow() + (lamps[i].at == &lamps[i]); }
