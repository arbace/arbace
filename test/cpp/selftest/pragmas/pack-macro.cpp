#define PK(n) _Pragma("pack(push, 1)") struct n { char c; int i; }; _Pragma("pack(pop)")
PK(M)
int main() { M m = {1, 2}; return m.i; }
