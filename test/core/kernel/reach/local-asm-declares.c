/* keep: tick(void) */
static int tick(void) { return 6; }
static int never(void) { __asm__(".globl tick"); return 0; }
int f(void) { return tick(); }
