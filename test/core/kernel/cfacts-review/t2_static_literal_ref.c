struct s { int a, b; };
static int turn(int n);
static int two(const struct s *p, int n) { int v = p->a; if (n) turn(n - 1); return v * 10 + p->a; }
static void put(struct s *p) { p->a = 9; }
static int turn(int n) { struct s *q; int r = 0; for (int i = 0; i < 1; i++) { r = n ? 1 : 2; } return r; }
static int one(int *p, int n);
static int lit(int n) { return one(&(static int){1}, n); }
static int one(int *p, int n) { int v = *p; if (n) lit(n - 1); else *p = 9; return v * 10 + *p; }
int main(void) { return lit(1) != 19; }
