// A reference bound by a conversion function: one returning a value and one returning an rvalue reference are candidates together, the object converted decides.

extern "C" int printf(const char *, ...); struct B { int v; B(int v) : v(v) {} B(const B &) = default; }; struct D : B { using B::B; };
struct Two { B &b; operator B &&() const { return static_cast<B &&>(b); } operator B() { return B(50); } }; struct Tr { B &b; operator const B &&() const { return static_cast<const B &&>(b); } operator B() { return B(60); } }; struct Am { B &b; operator B &&() { return static_cast<B &&>(b); } operator B() const { return B(70); } };
struct Sc { int &b; operator int &&() const { return static_cast<int &&>(b); } operator int() { return 80; } }; struct Rq { B &b; operator B &&() & { return static_cast<B &&>(b); } operator B() && { return B(90); } }; struct Dv { B &b; operator B &&() const { return static_cast<B &&>(b); } operator D() { return D(95); } };
struct Eq { operator B &&() const; operator B() const; }; struct Lc { operator const B &() const; }; struct Lm { operator B &() const; }; struct Ld { operator const D &() const; };
struct Two2 { Two2(int); Two2() = delete; }; int f(const B &b) { return b.v; } int g(B &&b) { return b.v; } int h(const int &i) { return i; } int k(int &&i) { return i; }
template <class T, class U> constexpr int c = __reference_constructs_from_temporary(T, U) * 10 + __is_convertible(U, T);
int main() { B b(1); int i = 2; Two t{b}; const Two ct{b}; Tr r{b}; Am a{b}; const Am ca{b}; Sc s{i}; const Sc cs{i}; Rq q{b}; const Dv cd{b};
  printf("%d %d %d %d %d|%d %d %d %d|", f(t), f(ct), f(r), f(a), f(ca), g(ct), g(ca), 0, 0); printf("%d %d %d %d|%d %d %d %d|%d %d %d\n", h(s), h(cs), k(cs), 0, f(q), f(Rq{b}), g(q), g(Rq{b}), f(cd), g(cd), 0);
  printf("%d %d|%d %d %d %d %d %d\n", __is_convertible(Eq, const B &), 0, c<B &&, Lc>, c<B &&, Lm>, c<B &&, Ld>, c<const B &, Lc>, c<const B &&, Lc>, c<const B &, Ld>);
  struct Dl { Dl() = delete; }; printf("%d %d\n", __is_literal_type(Dl), __is_literal_type(Two2)); }
