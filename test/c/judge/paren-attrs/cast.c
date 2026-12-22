__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int main(void) { void *v = (void *)sub; return ((int (__attribute__((ms_abi)) *)(int, int))v)(7, 7); }
