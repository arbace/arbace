/* keep: int q; } */
static int never = sizeof(struct inz { int q; });
int f(struct inz *p) { return p->q; }
