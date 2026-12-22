__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int call(int (__attribute__((ms_abi)) *(__attribute__((unused)) *))(int, int));
int call(int (__attribute__((ms_abi)) **fp)(int, int)) { return (*fp)(7, 7); }
int main(void) { int (__attribute__((ms_abi)) *f)(int, int) = sub; return call(&f); }
