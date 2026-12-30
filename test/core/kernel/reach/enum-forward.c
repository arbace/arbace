/* keep: E1 = 1 */
static int never(enum late *p);
struct holder { enum late *e; };
enum late { E1 = 1 };
int f(enum late v) { return v == E1; }
