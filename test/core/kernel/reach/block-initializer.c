/* dropped: spare */
static inline int asks(int x) { return x; }
int run(int x) { return x + 5; }
static inline int asks_not(void) { int spare __attribute__((unused)) = run(2); return 3; }
int f(void) { return asks(run(1)); }
