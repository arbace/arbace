/* keep: IA = 4 */
struct outer { enum { IA = 4, IB } e; };
int f(void) { return IB; }
