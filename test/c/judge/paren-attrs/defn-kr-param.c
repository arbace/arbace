__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int call(fp, a)
int (__attribute__((ms_abi)) *fp)(int, int);
int a;
{ return fp(a, a); }
int main(void) { return call(sub, 7); }
