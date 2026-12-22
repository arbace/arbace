__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int main(void) { return ((struct { int (__attribute__((ms_abi)) *f)(int, int); }){sub}).f(7, 7); }
