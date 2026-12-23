extern void ext(void);
static int g, g2;
static int f(int *p) { *p = 1; ext(); return *p; }
static int h(int *p) { *p = 1; return *p; }
int api(int *q) { return f(&g) + h(&g2) + h(q); }
int set(void) { g = 2; return 0; }
inline int in1(int *p) { return *p; }
int use(void) { int x = 1; return in1(&x); }
