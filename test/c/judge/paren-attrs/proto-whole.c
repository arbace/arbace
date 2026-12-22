int (__attribute__((ms_abi)) dif(int, int));
int (__attribute__((ms_abi)) dif(int a, int b)) { return a - b; }
int main(void) { return dif(7, 7); }
