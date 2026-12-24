// cpp-decltype-function-1224: a local class's member whose function type comes through its function template's argument,
// [temp.spec.general]/8: refused by name
// g++ 15.2: "data member 'f<int(int)>()::L::m' invalidly declared function type";
// clang++ 23: "data member instantiated with function type 'int (int)'" (main's run, 2026-12-24)
#include <stdio.h>
template<class T> int f() { struct L { T m; int k = 3; }; L l; return l.k; }
int main() { printf("%d\n", f<int(int)>()); return 0; }
