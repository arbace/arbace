int x;
int *(__attribute__((ms_abi)) get)(void) { return &x; }
int main(void) { return *get(); }
