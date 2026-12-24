// cpp-small-1224: the traits of a class's shape ([class.prop]): __is_trivial of a plain struct was 0 once its default constructor
// had been analyzed, and only virtual functions and bases made a class no standard-layout one; where clang++ 23 differs (E7, F4, F7, H1, H4), g++ 15.2 is followed
#include <cstdio>
#include <type_traits>
struct E1 {}; struct E2 : E1 { E1 e; }; struct E3 : E1 { int i; E1 e; }; struct E4 : E1 { int i; }; struct E5 : E4 { int j; }; struct E6 : E4 {}; struct E7 : E1 { E1 e[2]; };
struct F1 { int a; private: int b; }; class F2 { int a, b; }; struct F3 : virtual E1 {}; struct F4 { int &r; }; struct F5 { E2 x; }; struct F6 { union { int a; E1 b; }; int c; }; struct F7 : E1 { union { int a; E1 b; }; };
struct G1 : E1 {}; struct G2 : E1 {}; struct G3 : G1, G2 {}; struct G4 : E1 { E4 q; }; struct G5 { int a : 3; int : 0; int b : 4; }; struct G6 : G1 { static int s; protected: int t; };
template <class T> struct P1 { T t; P1() = default; }; struct N { N(int) {} }; struct H1 { H1() = delete; int x; }; struct H2 { H2(int = 0) {} }; struct H3 { H3(); int k; }; H3::H3() = default; struct H4 { const int c; }; struct H5 { int a[3]; const int *p; };
#define S(T) printf("%s:%d%d%d%d%d ", #T, (int)__is_standard_layout(T), (int)__is_trivial(T), (int)__is_pod(T), (int)std::is_trivially_default_constructible_v<T>, (int)std::is_default_constructible_v<T>);
int main() { S(E1) S(E2) S(E3) S(E4) S(E5) S(E6) S(E7) S(F1) S(F2) S(F3) S(F4) S(F5) S(F6) S(F7) S(G1) S(G3) S(G4) S(G5) S(G6) puts(""); S(P1<int>) S(P1<N>) S(H1) S(H2) S(H3) S(H4) S(H5) S(int[3]) S(E2[2]) S(int E4::*) puts(""); }
