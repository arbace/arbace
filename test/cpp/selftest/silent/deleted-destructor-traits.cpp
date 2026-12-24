// cpp-implicit-copies-2-1224: a class with a deleted destructor is trivially copyable, trivial and a POD for g++ 15.2 (its output; clang++ 23 calls the
// classes that hold one trivial too, which g++ does not, their default constructor being deleted)
extern "C" int printf(const char *, ...);
struct A { int a; }; struct B { int a = 1; }; struct C { int a; int b; C() = default; private: C(int); }; class D { D() = default; int a; }; struct E { virtual void f(); }; void E::f() { } struct J { ~J() { } };
struct R { ~R() = delete; }; struct R1 { R r; int k; }; struct R2 : R { }; struct R3 { virtual ~R3() = delete; }; class R4 { ~R4() = default; int a; }; struct R5 { R4 r; }; struct R6 { ~R6() = delete; J j; }; struct R7 { R r; J j; }; struct R8 { R r[2]; };
struct R9 { R9(const R9 &); ~R9() = delete; }; union Ra { R r; int i; }; union Rb { J j; int i; }; struct Rc : virtual A { ~Rc() = delete; }; struct Rd { ~Rd() = delete; int a = 3; }; class Re { ~Re() { } };
struct F { F(const F &) = delete; int a; }; struct Q { Q &operator=(const Q &) = delete; Q(const Q &) = delete; Q(Q &&) = delete; Q() = default; }; struct K { K() = default; K(int) { } int a; }; struct Y { protected: Y() = default; };
#define X(T) printf(#T " %d%d%d%d %d%d %d%d\n", __is_trivial(T), __is_pod(T), __is_trivially_copyable(T), __is_standard_layout(T), __is_trivial(T[2]), __is_pod(const T), __has_trivial_destructor(T), __is_trivially_copyable(T[3]));
int main() { X(A) X(B) X(C) X(D) X(E) X(J) X(R) X(R1) X(R2) X(R3) X(R4) X(R5) X(R6) X(R7) X(R8) X(R9) X(Ra) X(Rb) X(Rc) X(Rd) X(Re) X(F) X(Q) X(K) X(Y) }
