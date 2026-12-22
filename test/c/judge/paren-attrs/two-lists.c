__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int (__attribute__((ms_abi)) __attribute__((unused)) *fp)(int, int) = sub;
int main(void) { return fp(7, 7); }
