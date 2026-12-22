__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
int (__attribute__((ms_abi)) *tab[2])(int, int) = {sub, sub};
int main(void) { return tab[1](7, 7); }
