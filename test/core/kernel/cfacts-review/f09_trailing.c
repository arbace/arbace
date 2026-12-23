// a structure read past its end through its last member, int d[1] or (GNU C) int d[0]: a reference to the structure is too short
struct one { int n; int d[1]; }; struct none { int n; int d[0]; }; struct two { int n; int d[2]; };
static union { struct one o; struct none z; int raw[4]; } u = { .raw = {3, 1, 2, 3} };
static int f(const struct one *p) { int s = 0; for (int i = 0; i < p->n; i++) s = s * 10 + p->d[i]; return s; }
static int g(const struct none *p) { int s = 0; for (int i = 0; i < p->n; i++) s = s * 10 + p->d[i]; return s; }
static int h(const struct two *p) { return p->d[0] * 10 + p->d[1]; }
int main(void) { struct two t = {2, {4, 5}}; return f(&u.o) != 123 || g(&u.z) != 123 || h(&t) != 45; }
