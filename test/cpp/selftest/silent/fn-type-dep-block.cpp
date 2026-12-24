// cpp-decltype-function-1224: a function template's block-scope `T x;` instantiated with a function type is ill-formed
// ([temp.spec.general]/8)
// g++ 15.2: "variable 'x' has function type";
// clang++ 23: "variable instantiated with function type 'int (int)'" (main's run, 2026-12-24)
template<class T> int f() { T x; return 1; }
int main() { return f<int(int)>() - 1; }
