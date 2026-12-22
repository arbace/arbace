static int n; static void h(int **p) { n += **p; } static void hi(int *p) { n += 10 * *p; }
#define C(f) __attribute__((cleanup(f)))
static int id(int x) { return x; } static void hf(int (**p)(int)) { n += (*p)(5); }
int main(void) { { int (*C(hf) f)(int) = id; } return n != 5; }
