/* keep: return twice */
static int twice(int x) { return 2 * x; }
static int (*pick(void))(int);
static int (*(pick)(void))(int) { return twice; }
int f(int x) { return pick()(x); }
