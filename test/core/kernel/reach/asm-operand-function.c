/* keep: return 6 */
static int tick(void) { return 6; }
int f(void) { int r; __asm__("call %P1" : "=a"(r) : "i"(tick) : "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11", "cc", "memory"); return r; }
