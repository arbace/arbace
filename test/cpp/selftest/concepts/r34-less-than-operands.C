// { dg-do compile { target c++20 } }
// cpp-loud-1224: the < after an operand that is no template's name is the operator, [temp.names]/3
template <int N> struct il {}; constexpr int a = 7; struct S { int z; static const int k = 2; }; constexpr S so{3}; constexpr const S *sp = &so;
constexpr int ar[] = {4, 5};
il<so.z < 9> c1;
il<sp->z < 9> c2;
il<so.k < 9> c3;
il<'x' < 9> c4;
il<ar[1] < 6> c5;
il<true < 2> c6;
il<(int)a < 9> c7;
il<(volatile int)a < und5> c8; // { dg-error "not declared" }
il<(const int)a < und6> c9; // { dg-error "not declared" }
il<so.z < und7> c10; // { dg-error "not declared" }
il<ar[1] < und8> c11; // { dg-error "not declared" }
