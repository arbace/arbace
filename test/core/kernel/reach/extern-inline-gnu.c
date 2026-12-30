/* keep: return x + 1 */
/* keep: return x + 2 */
extern inline __attribute__((gnu_inline)) int g(int x) { return x + 1; }
int g(int x) { return x + 2; }
int f(int x) { return g(x); }
