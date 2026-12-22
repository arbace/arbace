__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int call(int (*(__attribute__((ms_abi)) *g)(void))(int)) { return g == 0; }
int main(void) { return !call(0); }
