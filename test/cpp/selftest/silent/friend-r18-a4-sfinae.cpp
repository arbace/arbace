// Access as SFINAE's answer ([temp.deduct.general]/8) beside requires: a private member type and a private static function in a
// return type, asked by the class's member template, its friend, a derived class's member (private: no) and a stranger; a
// default template argument of a member template, and a member's requires-clause ([class.access]/8 judges both as the member's).
// expected: 1 1 0 0 1 1 0
extern "C" int printf(const char *, ...);
template <class T> constexpr auto pick(T, int) -> decltype(typename T::X(), T::s(), 1) { return 1; }
template <class T> constexpr int pick(T, long) { return 0; }
struct A { private: using X = int; static constexpr int s() { return 0; } public:
  template <class T> static constexpr auto in(T, int) -> decltype(typename T::X(), T::s(), 1) { return 1; }
  template <class T> static constexpr int in(T, long) { return 0; }
  template <class T, class = typename T::X> static constexpr int dt(T, int) { return 1; }
  template <class T> static constexpr int dt(T, long) { return 0; }
  template <class T> static constexpr int rc(T, int) requires requires { typename T::X; } { return 1; }
  template <class T> static constexpr int rc(T, long) { return 0; }
  template <class T> friend constexpr auto fr(T, int) -> decltype(typename T::X(), T::s(), 1) { return 1; }
  template <class T> friend constexpr int fr(T, long) { return 0; }
};
struct D : A { template <class T> static constexpr auto dv(T, int) -> decltype(typename T::X(), 1) { return 1; }
               template <class T> static constexpr int dv(T, long) { return 0; } };
constexpr int out[] = {A::in(A{}, 0), fr(A{}, 0), D::dv(A{}, 0), pick(A{}, 0), A::dt(A{}, 0), A::rc(A{}, 0), pick(D{}, 0)};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
