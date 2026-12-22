__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
struct s { int (__attribute__((ms_abi)) *cb)(int, int); };
int main(void) { struct s s = {sub}; return s.cb(7, 7); }
