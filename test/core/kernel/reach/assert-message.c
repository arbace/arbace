/* keep: _Static_assert */
struct live { int v; };
static int layout(void) { return 1; }
_Static_assert(sizeof(struct live) == 4, "the layout");
int f(struct live *p) { return p->v; }
