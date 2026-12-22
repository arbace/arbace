static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
static void ha(int *(*p)[2]) { n += *(*p)[1]; }
int main(void) { int v = 4; { int *C(ha) a[2] = { &v, &v }; } return n != 4; }
