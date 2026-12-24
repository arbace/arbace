// Access as an answer of SFINAE and of requires ([temp.deduct.general]/8: an access check is part of the substitution): a
// private member asked for inside the class, by a friend and by a stranger; a protected member by a derived class, through its
// own type and through the base ([class.protected]); a member made public by a using-declaration ([namespace.udecl]/19).
// expected: 1 1 0 1 0 1 0 1 1 0
extern "C" int printf(const char *, ...);
template <class T> constexpr auto sf(T t, int) -> decltype(t.p, true) { return true; }
template <class T> constexpr bool sf(T, long) { return false; }
struct A {
  private: int p = 1;
  public: template <class T> static constexpr bool in(T t) { return requires { t.p; }; }
  template <class T> static constexpr bool in_sf(T t) { return sf2(t, 0); }
  template <class T> static constexpr auto sf2(T t, int) -> decltype(t.p, true) { return true; }
  template <class T> static constexpr bool sf2(T, long) { return false; }
  template <class T> friend constexpr bool fr(T t) { return requires { t.p; }; }
};
template <class T> constexpr bool st(T t) { return requires { t.p; }; }
struct B { protected: int q = 2; public: int r = 3; };
struct D : B {
  template <class T> static constexpr bool own(T &x) { return requires { x.q; }; }
  template <class T> static constexpr bool base(T &x) { return requires { x.q; }; }
};
struct E : B { using B::q; };
struct F : private B { };
template <class T> constexpr bool q_of(T &x) { return requires { x.q; }; }
template <class T> constexpr bool r_of(T &x) { return requires { x.r; }; }
constexpr B b{}; constexpr D d{}; constexpr E e{}; constexpr F f{};
constexpr int out[] = {A::in(A{}), fr(A{}), st(A{}), A::in_sf(A{}), sf(A{}, 0),
                       D::own(d), D::base(b), q_of(e), r_of(b), r_of(f)};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
