int (__attribute__((ms_abi)) dif)(a, b)
int a;
int b;
{ return a - b; }
int main(void) { return dif(7, 7); }
