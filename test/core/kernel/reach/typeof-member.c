/* keep: struct wraps */
struct { int an; } glob = { 2 };
struct wraps { __typeof__(glob) m; };
int f(void) { return glob.an; }
