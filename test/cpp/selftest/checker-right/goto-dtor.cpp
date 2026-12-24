// past a class with a trivial constructor and a destructor that is not: right since CWG 2256 (clang++ 23 refuses it)
struct D { int a; ~D(); }; int main() { goto L; D s; L: return 0; }
