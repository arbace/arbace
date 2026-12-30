/* keep: section(".text.merged") */
int run(int);
static inline int asks(void) { int run(int) __attribute__((section(".text.merged"))); return run(1); }
int run(int x) { return x + 5; }
