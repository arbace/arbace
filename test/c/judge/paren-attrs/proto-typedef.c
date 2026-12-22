typedef int fn(int, int);
fn (__attribute__((ms_abi)) dif);
int (__attribute__((ms_abi)) dif)(int a, int b) { return a - b; }
int main(void) { return dif(7, 7); }
