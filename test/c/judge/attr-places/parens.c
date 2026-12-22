static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
int main(void) { int v = 1; { int (C(hi) a) = 2; int (((C(hi) b))) = 3; } return n != 50; }
