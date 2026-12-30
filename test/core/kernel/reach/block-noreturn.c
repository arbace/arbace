/* keep: noreturn */
extern void stop(int);
static inline void asks(void) { void stop(int) __attribute__((noreturn)); stop(1); }
int asked(int x) { if (x) stop(x); return 5; }
