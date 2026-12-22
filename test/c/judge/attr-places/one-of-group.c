static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
int main(void) { int v = 1; { int *C(h) p = &v, q = 7, *r = &v; n += q - 7; } return n != 1; }
