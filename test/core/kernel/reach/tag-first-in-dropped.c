/* keep: struct late; */
struct holder { struct late *p; };
static int any(struct late *p) { return p != 0; }
struct late { int v; };
int f(struct late *p) { return any(p) + p->v; }
