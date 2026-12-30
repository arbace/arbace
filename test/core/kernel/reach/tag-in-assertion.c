/* keep: int v; } */
struct dead { int a; };
_Static_assert(sizeof(struct sa { int v; }) == sizeof(struct dead), "same");
int f(struct sa *p) { return p->v; }
