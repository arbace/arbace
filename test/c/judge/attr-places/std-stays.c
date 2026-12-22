static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
int main(void) { int v = 1; { int *[[gnu::cleanup(h)]] p = &v; (void) p; } return n; }
