/* keep: int v; } */
static struct rt { int v; } never(void) { struct rt r = { 1 }; return r; }
int f(struct rt *p) { return p->v; }
