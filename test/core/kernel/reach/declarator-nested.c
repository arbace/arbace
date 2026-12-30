/* keep: return deep1 */
static int deep0(int x) { return x; }
static int (*deep1(int n))(int) { return deep0; }
static int (*(*deep2(void))(int))(int);
static int (*(*deep2(void))(int))(int) { return deep1; }
int f(int x) { return deep2()(1)(x); }
