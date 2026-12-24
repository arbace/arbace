// cpp-decltype-function-1224: a variable template `T vt;` specialized with a function type is ill-formed ([temp.spec.general]/8)
// g++ 15.2: "variable 'vt' has function type";
// clang++ 23: "variable instantiated with function type 'int (int)'" (main's run, 2026-12-24)
template<class T> T vt;
int main() { int (*p)(int) = vt<int(int)>; return p != nullptr ? 0 : 1; }
