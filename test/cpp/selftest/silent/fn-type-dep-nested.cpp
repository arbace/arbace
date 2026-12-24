// cpp-decltype-function-1224: a member class's member whose function type comes through its enclosing class template's
// argument, [temp.spec.general]/8: refused by name, as the class template's own member is (fn-type-dep-member)
// g++ 15.2: "data member 'O<int(int)>::I::m' invalidly declared function type";
// clang++ 23: "data member instantiated with function type 'int (int)'" (main's run, 2026-12-24)
#include <stdio.h>
template<class T> struct O { struct I { T m; int k = 2; }; };
int main() { O<int(int)>::I i; printf("%d\n", i.k); return 0; }
