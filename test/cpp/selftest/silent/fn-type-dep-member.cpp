// cpp-decltype-function-1224: a class template's member `T m;` instantiated with a function type is ill-formed ([temp.spec.general]/8:
// a declaration that acquires a function type through a dependent type, not by a function declarator's form)
// g++ 15.2: "data member 'A<int(int)>::m' invalidly declared function type";
// clang++ 23: "data member instantiated with function type 'int (int)'" (main's run, 2026-12-24)
template<class T> struct A { T m; int k; };
A<int(int)> a;
int main() { return a.k; }
