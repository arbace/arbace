static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
static void hp(int ***p) { n += ***p; }
int main(void) { int v = 1, *w = &v; { int *C(hp) *p = &w; (void) p; } return n; }
