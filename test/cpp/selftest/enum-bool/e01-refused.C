// cpp-enum-bool-1224: what an enumeration refuses, one over bool as any other; the lines are g++ 15.2's errors and clang++ 23.1.5's.
// std: gnu++23
enum E : bool { F, T }; enum class C : bool { no, yes }; enum I : int { J, K }; enum P { Q, R }; int n;
enum X : bool { A = 2 }; // { dg-error "" }
enum Y : bool { B = 1, D }; // { dg-error "" }
E e1 = 1; // { dg-error "" }
E e2 = E{2}; // { dg-error "" }
C c1 = true; // { dg-error "" }
int i1 = C::yes; // { dg-error "" }
E e3 = (E)nullptr; // { dg-error "" }
E e4 = (E)&n; // { dg-error "" }
I i2 = (I)nullptr; // { dg-error "" }
I i3 = reinterpret_cast<I>(&n); // { dg-error "" }
P p1 = (P)&n; // { dg-error "" }
constexpr E e5 = (E)2.0; // { dg-error "" }
void f1(E e) { e |= T; } // { dg-error "" }
void f2(E e) { ++e; } // { dg-error "" }
void f3(I e) { e |= K; } // { dg-error "" }
void f4(I e) { e--; } // { dg-error "" }
void f5(P e) { e += 1; } // { dg-error "" }
void f6(E e) { e = true; } // { dg-error "" }
