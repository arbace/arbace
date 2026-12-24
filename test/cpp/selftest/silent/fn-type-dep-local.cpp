// cpp-decltype-function-1224: a local class's member whose function type comes through its function template's argument,
// [temp.spec.general]/8: refused by name
#include <stdio.h>
template<class T> int f() { struct L { T m; int k = 3; }; L l; return l.k; }
int main() { printf("%d\n", f<int(int)>()); return 0; }
