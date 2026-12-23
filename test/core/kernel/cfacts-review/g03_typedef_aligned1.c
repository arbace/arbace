typedef int un __attribute__((aligned(1)));
struct b { char c; un i; };
static int f(const un *p) { return *p; }
static int g(un *p) { return p[1]; }
int main(void) { struct b y = {1, 4}; struct { char c; un a[2]; } z = {1, {2, 3}}; return f(&y.i) != 4 || g(z.a) != 3; }
