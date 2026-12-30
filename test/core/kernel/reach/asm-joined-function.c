/* keep: tick(void) */
static int tick(void) { return 6; }
int f(void) { int r; __asm__("call ti" "ck" : "=a"(r) : : "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "cc", "memory"); return r; }
