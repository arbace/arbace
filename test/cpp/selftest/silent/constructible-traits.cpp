// cpp-small-1224: is_constructible of aggregates (no elided braces in parentheses, C++20's arrays) and through inherited constructors
// (no base object makes one; a protected constructor stays so)
#include <cstdio>
struct A { int x, y; }; struct AB : A { int z; }; struct Arr { int a[2]; int b; };
struct X { explicit X(int) {} }; struct Y { X x; int k; }; struct Z { int a = 3; int b; }; struct Pr { private: int q; public: int r; };
struct B { B(int) {} }; struct I : B { using B::B; }; struct Q { protected: Q(int) {} public: Q(char, char) {} }; struct R : Q { using Q::Q; };
struct V { virtual void f() {} int a; }; union U { int a; double d; }; struct Rf { const int &r; int k; };
struct IL { B b; }; struct Copy { Copy(const Copy &) {} Copy(int) {} }; struct IC : Copy { using Copy::Copy; };
#define C(...) printf("%d ", (int)__is_constructible(__VA_ARGS__));
#define K(...) printf("%d ", (int)__is_nothrow_constructible(__VA_ARGS__));
int main() {
  C(A, int) C(A, int, int) C(A, int, int, int) C(A, long, double) C(A, A) C(A, const A &) C(A, void *) C(A) puts("");
  C(AB, A, int) C(AB, int, int) C(AB, A) C(AB, int, int, int) C(Arr, int, int) C(Arr, int[2], int) puts("");
  C(Y, int, int) C(Y, X, int) C(Y, X) C(Y) C(Z, int) C(Z, int, int) C(Z) C(Pr, int) C(Pr) C(V, int) C(U, int) C(U, double) C(U, int, int) puts("");
  C(Rf, int) C(Rf, int &) C(Rf, const int &, int) C(IL, int) C(IL, B) puts("");
  C(int[2], int) C(int[2], int, int) C(int[2], int, int, int) C(int[], int) C(int[], int, int) C(int[]) C(int[2]) C(A[2], A) C(A[2], int) C(A[2], A, A) C(int[2], void *) C(char[4], const char (&)[4]) C(int[2], int[2]) C(X[2], X) C(X[1], X, X) C(X[2], X, X) C(const int[2], int) puts("");
  C(I, B) C(I, const B &) C(I, B &) C(I, I) C(I, int) C(I, const I &) C(R, int) C(R, char, char) C(R, R) C(R, Q) C(IC, Copy) C(IC, int) C(IC, IC) puts("");
  K(A, int) K(A, int, int) K(int[2], int) K(Y, X, int) K(IL, B) K(IL, int) puts("");
  return 0; }
