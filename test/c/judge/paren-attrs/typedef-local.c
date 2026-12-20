__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int main(void) { typedef int (__attribute__((ms_abi)) *cb_t)(int, int); cb_t f = sub; return f(7, 7); }
