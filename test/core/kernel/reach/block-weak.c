/* keep: weak */
extern int hook(int);
static inline int asks(void) { int hook(int) __attribute__((weak)); return hook(1); }
int asked(int x) { return hook ? hook(x) : 0; }
