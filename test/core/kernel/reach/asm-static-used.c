/* keep: tick(void) */
static int tick(void) __attribute__((used));
static int tick(void) { return 6; }
__asm__(".pushsection .data\n.globl at\nat:\t.quad\ttick\n.popsection\n");
int f(void) { return 0; }
