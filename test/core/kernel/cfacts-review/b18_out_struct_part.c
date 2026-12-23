struct s { int a, b; };
static void f(struct s *p) { p->a = 1; }
static void g(struct s *p) { *p = (struct s){p->b, 1}; }
static void h(int *p) { int t = ({ *p = 1; 2; }); *p += t; }
int main(void) { struct s v = {5, 6}; f(&v); g(&v); int x = 0; h(&x); return v.a != 6 || x != 3; }
