__attribute__((ms_abi)) int sub(int a, int b) { return a - b; }
struct s { struct { int a; } x, (__attribute__((unused)) *y); int (__attribute__((ms_abi)) *cb)(int, int); };
int main(void) { struct s s = {{0}, 0, sub}; return s.cb(7, 7); }
