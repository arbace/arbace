// The special members defined as deleted ([class.default.ctor]/2, [class.copy.ctor]/10, [class.copy.assign]/7, [class.dtor]/7), asked by
// decltype and by the traits, each class ten times: copied, moved, copy- and move-assigned, made of nothing. The code generator had
// answered as if none were deleted, a move-only class copyable, without a word (fault-classes-1223). At C++20, a closure's assignment
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
struct NC { NC() {} NC(const NC &) = delete; NC &operator=(const NC &) = delete; };
struct MO { MO() {} MO(MO &&) {} MO &operator=(MO &&) { return *this; } };
struct ND { ND(int) {} }; struct NX { ~NX() = delete; };
struct H1 { NC n; }; struct H2 : NC {}; struct H3 { MO m; }; struct H4 : MO { int i; }; struct H5 { const int c = 1; };
struct H6 { int &r; }; struct H7 { ND d; }; struct H8 { NX x; }; struct H9 { NC a[2]; }; struct OK { int i; };
struct M1 { M1(M1 &&) {} int i; }; struct U1 { union { NC n; int i; }; U1() {} };
struct CA { CA() {} CA(const CA &) {} CA &operator=(const CA &) { return *this; } CA &operator=(CA &&) = delete; }; struct HA { CA a; };
struct V1 { union { MO m; int i; }; }; union V2 { ND d; int i; }; struct V3 { union { OK o; int i; } u; }; struct DF { DF() = default; DF(const DF &) = default; const int k; };
struct RR { int &&r; }; struct VB : virtual NC {}; struct PC { PC() {} PC(PC &) {} }; struct HP { PC p; };
template <class A, class = decltype(A(dv<const A &>()))> char cc(int); template <class A> long cc(...);
template <class A, class = decltype(A(dv<A>()))> char mc(int); template <class A> long mc(...);
template <class A, class = decltype(dv<A &>() = dv<const A &>())> char ca(int); template <class A> long ca(...);
template <class A, class = decltype(dv<A &>() = dv<A>())> char ma(int); template <class A> long ma(...);
template <class A, class = decltype(A())> char dc(int); template <class A> long dc(...);
#define R(A) printf(#A " %d %d %d %d %d | %d %d %d %d %d\n", (int)sizeof(cc<A>(0)), (int)sizeof(mc<A>(0)), (int)sizeof(ca<A>(0)), (int)sizeof(ma<A>(0)), (int)sizeof(dc<A>(0)), \
  (int)__is_constructible(A, const A &), (int)__is_constructible(A, A), (int)__is_assignable(A &, const A &), (int)__is_assignable(A &, A), (int)__is_constructible(A));
int main() { R(OK) R(NC) R(MO) R(H1) R(H2) R(H3) R(H4) R(H5) R(H6) R(H7) R(H9) R(M1) R(U1) R(H8) R(CA) R(HA) R(V1) R(V2) R(V3) R(DF) R(RR) R(VB) R(PC) R(HP) auto l1 = [] {}; int z = 0; auto l2 = [z] {}; NC &nr = *new NC; auto l3 = [&nr] {}; typedef decltype(l1) L1; typedef decltype(l2) L2; typedef decltype(l3) L3; R(L1) R(L2) R(L3) return 0; }
