static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
#define GUARD(T, f) T C(f)
int main(void) { int v = 1; { GUARD(int *, h) p = &v; } return n != 1; }
