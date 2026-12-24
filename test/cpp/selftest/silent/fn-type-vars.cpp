// cpp-decltype-function-1224: declarations without an initializer that fn-road-node leaves to declare-var!, their types no
// function's: a placeholder for a deduced class type (`D d;`, D<int> by its default argument; at 291e6037b7 "unknown type D";
// `N::E ne;` qualified), a class's static members and a namespace's variables defined by qualified declarators
#include <stdio.h>
template<class T = int> struct D { T v{}; int k = 7; };
D d;
struct S { static int x; enum { K = 3 }; static int b[K]; };
int S::x;
int S::b[K];
namespace N { extern int y; extern int z; struct C { static C c; int m = 5; }; template<class T = long> struct E { T v = 4; }; }
int N::y = 3;
int N::z;
N::C N::C::c;
N::E ne;
int main() { D e; N::E nf; printf("%d %d %d %d %d %d %d %d\n", d.v, d.k + e.k, S::x, (int)sizeof S::b, N::y, N::z, N::C::c.m, (int)(ne.v + nf.v)); return 0; }
