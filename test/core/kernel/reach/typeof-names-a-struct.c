/* keep: glob */
struct { int an; } glob = { 2 };
typedef __typeof__(glob) gl_t;
int f(void) { return glob.an; }
