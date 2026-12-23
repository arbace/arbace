static int f(const int *p, int **q) { int s = *p; **q = 9; return s * 10 + *p; }
struct b { int *p; struct { int *r[3]; } in; };
static int one(void) { int x = 1; int *q[2] = {0, &x}; return f(&x, &q[1]); }
static int two(void) { int x = 1; struct b v = {.in = {.r = {[1 ... 2] = &x}}}; return f(&x, &v.in.r[2]); }
static int three(void) { int x = 1; struct b v = (struct b){&x}; return f(&x, &v.p); }
static int four(void) { int x = 1; for (int *q = &x, i = 0; i < 1; i++) return f(&x, &q); return 0; }
static int five(void) { int x = 1, c = 1; int *q = c ? &x : 0; return f(&x, &q); }
static int six(void) { int x = 1; auto q = &x; __auto_type r = q; return f(&x, &r); }
static int seven(void) { int x = 1; struct b v = ({ int z; (struct b){&x}; }); return f(&x, &v.p); }
static int eight(void) { int x = 1; struct b v[1] = {{{}}}; v[0] = (struct b){.in.r[1] = &x}; return f(&x, &v->in.r[1]); }
static int nine(void) { int x = 1; int *q; return f((q = &x), &q); }
static int ten(void) { int x = 1; union { int *p; long l; } u = {&x}; return f(&x, &u.p); }
int main(void) { return one() != 19 || two() != 19 || three() != 19 || four() != 19 || five() != 19 || six() != 19 || seven() != 19 || eight() != 19 || nine() != 19 || ten() != 19; }
