/* keep: section */
/* keep: int v = 5 */
extern int v;
extern int v __attribute__((section("mine")));
int v = 5;
int f(void) { return v; }
