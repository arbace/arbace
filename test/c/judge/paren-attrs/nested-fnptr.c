__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int (__attribute__((ms_abi)) *(__attribute__((ms_abi)) *gp)(void))(int, int);
__attribute__((ms_abi)) int (__attribute__((ms_abi)) *get(void))(int, int) { return sub; }
int main(void) { gp = get; return gp()(7, 7); }
