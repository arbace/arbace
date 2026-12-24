// The same explicit specialization defined twice, [basic.def.odr]/1, and beside it others of its type, taken (cpp-spec-key-1224); g++ 15.2 and clang++ 23 agree
template <class T> struct X { template <int N> int m() { return 0; } };
struct S { template <class T> int n() { return 300; } template <int N> int k() { return 1; } template <auto V> int a() { return 2; } int q() { return 3; } };
template <> int S::n<int>() { return 10; }
template <> int S::n<int>() { return 11; }  // { dg-error "redefinition" }
template <> int S::k<1>() { return 10; }
template <> int S::k<2>() { return 10; }
template <> int S::k<1>() { return 11; }  // { dg-error "redefinition" }
template <> int S::a<1>() { return 10; }
template <> int S::a<1u>() { return 10; }
template <> int S::a<true>() { return 10; }
template <> int S::a<1u>() { return 11; }  // { dg-error "redefinition" }
template <> int S::a<'a'>() { return 10; }
template <> template <> int X<int>::m<1>() { return 1; }
template <> template <> int X<int>::m<2>() { return 1; }
template <> template <> int X<long>::m<1>() { return 1; }
template <> template <> int X<int>::m<1>() { return 1; }  // { dg-error "redefinition" }
int main() { return S().q(); }
