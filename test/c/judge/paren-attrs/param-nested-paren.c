__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int call(int (__attribute__((ms_abi)) *(__attribute__((unused)) fp))(int, int)) { return fp(7, 7); }
int main(void) { return call(sub); }
