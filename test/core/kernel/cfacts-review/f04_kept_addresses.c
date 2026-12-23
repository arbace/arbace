// an object's address elsewhere: in a static's initializer, a nested function, an unknown callee's reach, a pass that writes
extern int rand(void);
static int in_data = 1, by_call = 1, by_pass = 1, passed = 1, quiet_one = 1;
static int *const table[] = { &in_data };
static int a(const int *p) { int s = *p; *table[0] = 7; return s * 10 + *p; }
static int b(const int *p) { int s = *p; rand(); return s * 10 + *p; }
void outside(void) { by_call = 9; }
static void (*volatile hook)(void) = outside;
static int c(const int *p) { int s = *p; hook(); return s * 10 + *p; }
static void set(int *p) { *p = 8; }
static int d(const int *p) { int s = *p; set(&passed); return s * 10 + *p; }
static int e(const int *p) { int s = *p; set(&by_pass); return s * 10 + *p; }
static int f(int *p) { *p = 2; return quiet_one * 10 + *p; }
static int g(int *p) { *p = 3; return *p; }
static int n(void) { int o = 1; int in(void) { return o; } return g(&o) * 10 + in(); }
int main(void) { int x = 1; return a(&in_data) != 17 || b(&x) != 11 || c(&by_call) != 19 || d(&passed) != 18 || e(&x) != 11 || f(&quiet_one) != 22 || n() != 33; }
