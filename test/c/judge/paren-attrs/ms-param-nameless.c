/* queue 873: ms_abi before a nameless parameter */
int sub(int a, int b) { return a - b; }
int call(__attribute__((ms_abi)) int (*)(int, int));
int main(void) { return sub(2, 2); }
