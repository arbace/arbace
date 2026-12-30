/* A .c that depot.c and clerk.c include: what it declares is each one's own, no header's, though both have one text of it. Arbace's own, EPL-1.0. */
struct cellar { struct shelf *first; int depth; };
static int cellar_steps(const struct cellar *c) { return c->depth * 7 + (c->first ? shelf_level(c->first) : 0); }
static int cellar_deep(const struct cellar *c, int n) { return cellar_steps(c) > n; }
