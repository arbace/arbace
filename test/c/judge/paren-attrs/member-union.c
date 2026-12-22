__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
union u { int (__attribute__((ms_abi)) *cb)(int, int); long l; };
int main(void) { union u u = {sub}; return u.cb(7, 7); }
