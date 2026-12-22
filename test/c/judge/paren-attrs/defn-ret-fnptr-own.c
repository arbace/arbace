int neg(int a) { return -a; }
int (*(__attribute__((ms_abi)) get)(void))(int) { return neg; }
int main(void) { return get()(0); }
