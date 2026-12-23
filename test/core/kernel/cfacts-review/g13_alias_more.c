int x = 1; 
__asm__(".globl y2\n.set y2, x\n");
extern int y2;
static int z = 1; static int z2 __attribute__((alias("z")));
extern __typeof__(z) z3 __attribute__((weak, alias("z")));
static int f(int *d, const int *s) { *d = 5; return *s; }
int arr[4] = {1,2,3,4}; extern int tail[2] __asm__("arr");
int main(void) { return f(&x, &y2) != 5 || f(&z, &z2) != 5 || f(&arr[1], &tail[1]) != 5; }
