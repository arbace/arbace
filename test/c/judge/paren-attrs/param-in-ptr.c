__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int (*w)(int (__attribute__((ms_abi)) *)(int, int));
int call(int (__attribute__((ms_abi)) *fp)(int, int)) { return fp(7, 7); }
int main(void) { w = call; return w(sub); }
