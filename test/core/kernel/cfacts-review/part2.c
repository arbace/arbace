extern void ext(void);
static int f(const int *p) { int s = *p; ext(); return s * 10 + *p; }
int api(void) { extern int shared; return f(&shared); }
extern int shared2;
static int h(const int *p) { int s = *p; ext(); return s * 10 + *p; }
int api2(void) { return h(&shared2); }
