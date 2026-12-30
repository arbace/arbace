/* keep: cell_a __attribute__ */
static int cell_a __attribute__((section("mine"), used)) = 4;
extern int first[] __asm__("__start_mine");
extern int last[] __asm__("__stop_mine");
int f(void) { return last - first; }
