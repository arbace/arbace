__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int main(void) { int (__attribute__((ms_abi)) *fp)(int, int) = sub; return fp(7, 7); }
