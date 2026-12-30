/* keep: union late; */
extern int no_one(union late *p), no_other;
struct holder { union late *p; };
static int any(union late *p) { return p != 0; }
union late { int v; };
int f(union late *p) { return any(p) + p->v; }
