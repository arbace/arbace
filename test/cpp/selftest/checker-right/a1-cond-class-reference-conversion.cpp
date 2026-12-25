// cpp-checker-cond-1224 (review, a32a's c8-class-reference-conversion): operator X & likewise, the result X's lvalue
extern "C" int printf(const char *, ...); int b = 1; struct X { int v; }; struct C { X &r; operator X &() { return r; } }; int main() { X i{1}, k{2}; C c{i}; (b ? c : k).v = 9; return i.v; }
