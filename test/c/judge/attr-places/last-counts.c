static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
static void last(int **p) { n += 100; }
int main(void) { int v = 1; { int *C(h) p C(last) = &v; } return n != 100; }
