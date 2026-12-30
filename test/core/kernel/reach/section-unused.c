static int cell_a __attribute__((section("mine"))) = 4;
extern int first[] __asm__("__start_mine") __attribute__((weak));
int f(void) { return first != 0; }
