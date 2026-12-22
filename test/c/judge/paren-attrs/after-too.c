__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int (__attribute__((ms_abi)) *fp)(int, int) __attribute__((unused)) = sub;
int main(void) { return fp(7, 7); }
