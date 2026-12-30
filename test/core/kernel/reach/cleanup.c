/* keep: *p = 0 */
static void tidy(int *p) { *p = 0; }
int f(void) { int v __attribute__((cleanup(tidy))) = 3; return v; }
