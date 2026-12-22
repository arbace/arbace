static int x = 1, y[2] = {1, 2};
static int f(int *d, const int *s) { *d = 5; return *s; }
static int g(int **pp) { return f(&pp[1][0], &y[0]); }
static int g2(int **pp) { return f(&(*pp)[0], &x); }
static int g3(int ***pp) { return f(&(**pp)[0], &x); }
static int g4(int **pp) { return f(*pp, &x); }
static int g5(int **pp) { return f(pp[0], &x); }
struct n { struct n *next; int v; struct n *ar[2]; };
static int g6(struct n *p) { return f(&p->next->next->v, &x); }
static int g7(struct n *p) { return f(&p->ar[1]->v, &p->v); }
static int g8(struct n *p) { return f(&(*p->next).v, &p->v); }
static int g9(struct n *p) { return f(&p->next[0].v, &p->v); }
int main(void) { int *t[2] = {&x, y}; int **tt = t; struct n a = {0, 1}, b = {&a, 1}; a.next = &a; a.ar[1] = &a; int r = g(t) == 5; x = 1; r = r && g2(t) == 5; x = 1; r = r && g3(&tt) == 5; x = 1; r = r && g4(t) == 5; x = 1; r = r && g5(t) == 5; r = r && g6(&b) == 5; r = r && g7(&a) == 5; a.v = 1; r = r && g8(&a) == 5; a.v = 1; return !(r && g9(&a) == 5); }
