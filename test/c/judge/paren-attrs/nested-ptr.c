__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int (__attribute__((ms_abi)) *(__attribute__((unused)) *pp))(int, int);
int main(void) { int (__attribute__((ms_abi)) *fp)(int, int) = sub; pp = &fp; return (*pp)(7, 7); }
