__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int main(void) { return _Generic(&sub, int (__attribute__((ms_abi)) *)(int, int): 0, default: 1); }
