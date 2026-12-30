/* keep: __used__ */
/* keep: return x + 1 */
static int seen(int) __attribute__((__used__));
static int seen(int x) { return x + 1; }
int f(void) { return 0; }
