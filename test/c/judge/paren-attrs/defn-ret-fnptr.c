__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int (__attribute__((ms_abi)) *get(void))(int, int) { return sub; }
int main(void) { return get()(7, 7); }
