/* keep: static int v */
static int v = 5;
extern int v;
int f(void) { return v; }
