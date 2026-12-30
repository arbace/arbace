/* keep: return x + 3 */
static int target_one(int) __asm__("t1");
static int target_one(int x) { return x + 3; }
extern int other(int) __attribute__((alias("t1")));
int f(void) { return 0; }
