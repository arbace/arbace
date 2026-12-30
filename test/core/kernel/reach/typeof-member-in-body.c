/* keep: struct inner */
/* dropped: once(int x) */
struct { int an; } glob = { 2 };
static int gone(void) { struct inner { __typeof__(glob) m; } q = { glob }; return q.m.an; }
static int once(int x) { union { __typeof__(x) v; char c[1]; } u = { x }; return u.v; }
int f(void) { return glob.an; }
