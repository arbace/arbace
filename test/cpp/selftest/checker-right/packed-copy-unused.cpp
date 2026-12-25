// cpp-implicit-copies-1224: an implicit copy that would bind a packed field of a class not copied trivially, or take X(X &) alone, is no error
// where it is not used, nor where the program only asks
struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x) {} }; struct TR { int v; };
struct A { char c; [[gnu::packed, gnu::aligned(4)]] NT n; A(int i) : c(1), n(i) {} }; struct B { A a; }; struct C : A { C(); };
struct D { char c; [[gnu::packed]] NT n; D(int); D(const D &) = default; }; template <class T> struct E { char c; [[gnu::packed]] T n; };
A a(1); D d(1); E<TR> e; E<TR> e2 = e; bool t = __is_constructible(A, const A &); int s = sizeof(D(d));
struct X { int v; X(); X(X &); }; struct Y { X x; }; struct Z { Y y[2]; int k; }; Y y; Z z; int f(Y &p, Z &q) { Y r = p; Z w(q); return r.x.v + w.k; }
bool u = __is_constructible(Y, const Y &);
int main() { }
