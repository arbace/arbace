/* keep: target_one(int x) */
int target_one(int x) { return x; }
extern int other(int) __attribute__((alias("target" "_one")));
int f(void) { return 0; }
