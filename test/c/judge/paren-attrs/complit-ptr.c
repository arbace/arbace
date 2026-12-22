__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int main(void) { return (*(int (__attribute__((ms_abi)) *[1])(int, int)){sub})(7, 7); }
