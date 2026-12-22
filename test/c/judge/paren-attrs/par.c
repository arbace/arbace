int sz;
int call (int (__attribute__((mode(DI))) int foo)) { return _Generic(&call, int (*)(int (*)(int)): 1, int (*)(int (*)(long)): 2, int (*)(int (*)(long long)): 2, default: 3); }
int main(void) { return call(0) - 2; }
