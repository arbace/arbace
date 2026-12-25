// cpp-right-1225: a defaulted == is defined as deleted where a subobject has no usable one (none, deleted, private), or for a reference or variant
// member, [class.compare.default]/2: no refusal of the program that never uses it, and a requirement's answer is no (a32a's reading)
extern "C" int printf(const char *, ...);
template <class T> concept Eq = requires(const T &a) { a == a; };
struct O { int o[2]; }; struct Oo { int k; O o[2]; bool operator==(const Oo &) const = default; }; struct Op { O o; bool operator==(const Op &) const = default; };
struct X { int v; bool operator==(const X &) const = delete; }; struct Q { X x[2]; bool operator==(const Q &) const = default; }; struct Qp { X x; bool operator==(const Qp &) const = default; };
class Pv { int v; bool operator==(const Pv &) const = default; friend struct F; }; struct R { Pv x[2]; bool operator==(const R &) const = default; }; struct F { Pv x[2]; bool operator==(const F &) const = default; };
struct Un { union { int a; float b; } u[2]; bool operator==(const Un &) const = default; }; struct Rf { int &r; bool operator==(const Rf &) const = default; };
struct A { O n; friend bool operator==(const A &, const A &) = default; }; struct C { A a; bool operator==(const C &) const = default; }; struct J : O { bool operator==(const J &) const = default; };
struct L { L *n; int v[2]; bool operator==(const L &) const = default; }; template <class T> struct T1 { T t; bool operator==(const T1 &) const = default; };
int main() {
  printf("%zu %d%d%d%d%d%d%d%d\n", sizeof(Oo) + sizeof(Op), Eq<Oo>, Eq<Op>, Eq<Q>, Eq<Qp>, Eq<R>, Eq<F>, Eq<Un>, Eq<Rf>);
  printf("%d%d%d%d%d%d%d\n", Eq<A>, Eq<C>, Eq<J>, Eq<L>, Eq<T1<int>>, Eq<T1<O>>, Eq<T1<T1<A>>>);
}
