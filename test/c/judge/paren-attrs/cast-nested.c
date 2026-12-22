__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int main(void) { int (__attribute__((ms_abi)) *f)(int, int) = sub; void *v = &f; return (*(int (__attribute__((ms_abi)) *(__attribute__((unused)) *))(int, int))v)(7, 7); }
