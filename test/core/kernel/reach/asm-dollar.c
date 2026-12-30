/* keep: tick(int x) */
static int tick(int x) { return x + 7; }
int f(void) { long r; __asm__("movq $tick, %0" : "=r"(r)); return (int)r; }
