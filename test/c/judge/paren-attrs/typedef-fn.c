__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
typedef int (__attribute__((ms_abi)) cb)(int, int);
int main(void) { cb *f = sub; return f(7, 7); }
