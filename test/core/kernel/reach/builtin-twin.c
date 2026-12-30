/* keep: return n + 7 */
static unsigned long strlen_twin(const char *s) { return 7; }
static int ffs(int n) { return n + 7; }
int f(int x) { return __builtin_ffs(x) + ffs(x); }
