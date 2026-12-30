/* keep: tick(void) */
static int tick(void) __asm__("tock");
static int tick(void) { return 6; }
int f(void) { int r; __asm__("call tock" : "=a"(r) : : "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "cc", "memory"); return r; }
