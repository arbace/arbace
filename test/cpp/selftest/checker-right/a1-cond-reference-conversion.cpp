// cpp-checker-cond-1224 (review, a32a's c7-reference-conversion): operator int & binds the other lvalue's type directly ([expr.cond]/4.1)
extern "C" int printf(const char *, ...); int b = 1; struct C { int &r; operator int &() { return r; } }; int main() { int i = 1, k = 2; C c{i}; (b ? c : k) = 9; return i; }
