/* dropped: tick_4(void) */
static int tick_4(void) { return 6; }
int f(void) { int r; __asm__("call tick_%c1" : "=a"(r) : "i"(4) : "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "cc", "memory"); return r; }
