__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
__typeof__(int (__attribute__((ms_abi)) *)(int, int)) f = sub;
int main(void) { return f(7, 7); }
