/* keep: int v; } */
extern struct late *lp;
int g(void) { return lp != 0; }
struct late { int v; };
int f(void) { return lp->v; }
