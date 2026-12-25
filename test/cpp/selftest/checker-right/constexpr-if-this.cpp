// cpp-ordinary-cures-1225: an if constexpr's condition on this->n in a member function and a member template: the branch taken is the
// one the condition names; the other, discarded, names a member S<N> lacks (the checker had taken the else, "no member named 'missing'")
struct N { int n = 6; };
template <class B> struct S : B {
  int a() { if constexpr (requires { this->n; }) return this->n; else return this->missing; }
  template <class T> int f(T t) { if constexpr (requires { this->n; }) return this->n + t; else return this->missing; }
};
int main() { S<N> s; return s.a() + s.f(1) - 13; }
