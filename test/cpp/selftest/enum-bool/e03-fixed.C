// cpp-enum-bool-2-1224: an enumerator's value where the underlying type is fixed is a converted constant expression of it, [dcl.enum]/5: no floating value
// ([expr.const]/12) and no nullptr; the lines are g++ 15.2's errors and clang++ 23.1.5's, the others both take.
// std: gnu++23
constexpr double d = 1.0;
enum A1 : bool { h1 = 1.0 }; // { dg-error "" }
enum A2 : bool { h2 = 0.0 }; // { dg-error "" }
enum class A3 : bool { h3 = 1.0f }; // { dg-error "" }
enum A4 : int { h4 = 1.0 }; // { dg-error "" }
enum A5 : unsigned char { h5 = 1.5f }; // { dg-error "" }
enum class A6 { h6 = 2.0 }; // { dg-error "" }
enum A7 : bool { h7 = d }; // { dg-error "" }
enum A8 : bool { h8 = nullptr }; // { dg-error "" }
template <class T> struct X { enum A : bool { h = (T)1 }; }; // { dg-error "" }
template <class T> struct Y { enum A : T { h = 1.0 }; }; // { dg-error "" }
enum B1 : bool { k1 = (bool)1.0, k0 = d == 0.0 }; enum B2 : int { k2 = (int)2.5 }; enum class B3 { k3 = 1.0 + 1 > 1 };
static_assert(k1 && !k0 && k2 == 2 && (int)B3::k3 == 1 && X<int>::h == 1);
int i = X<double>::h; int j = Y<bool>::h;
