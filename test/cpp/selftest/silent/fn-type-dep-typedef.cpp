// cpp-decltype-function-1224: the same through a member typedef of the parameter: `typedef T F; F m;` is ill-formed for a function
// type T ([temp.spec.general]/8)
// g++ 15.2: "data member 'W<int(int)>::m' invalidly declared function type";
// clang++ 23: "data member instantiated with function type 'F' (aka 'int (int)')" (main's run, 2026-12-24)
template<class T> struct W { typedef T F; F m; int k; };
W<int(int)> w;
int main() { return w.k; }
