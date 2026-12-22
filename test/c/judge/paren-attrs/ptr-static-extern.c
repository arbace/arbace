__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
static int (__attribute__((ms_abi)) *fp)(int, int) = sub;
extern int (__attribute__((ms_abi)) *ep)(int, int);
int (__attribute__((ms_abi)) *ep)(int, int) = sub;
int main(void) { return fp(7, 7) + ep(1, 1); }
