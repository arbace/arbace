/* keep: tick(void) */
static int tick(void) { return 6; }
__asm__(".pushsection .data\n.globl at\nat:\t.quad \164ic\x6b\n.popsection\n");
int f(void) { return 0; }
