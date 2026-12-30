/* keep: return x + 1 */
/* keep: extern int g(int) */
inline int g(int x) { return x + 1; }
extern int g(int);
int f(int x) { return x; }
