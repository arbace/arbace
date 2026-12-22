__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
struct s { int a; } x, (__attribute__((unused)) *y);
int main(void) { return x.a + (y != 0); }
