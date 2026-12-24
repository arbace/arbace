// A function template's return type whose comma's two operands both fail in the substitution, a base's private members named through
// the derived class: a substitution failure ([temp.deduct.general]/8), the other overload chosen, neither reported (friend-r18-a4-sfinae.cpp)
template <class T> constexpr auto pick(T, int) -> decltype(typename T::X(), T::s(), 1) { return 1; }
template <class T> constexpr int pick(T, long) { return 0; }
struct A { private: using X = int; static constexpr int s() { return 0; } public:
  template <class T> friend constexpr auto fr(T, int) -> decltype(typename T::X(), T::s(), 1) { return 1; }
  template <class T> friend constexpr int fr(T, long) { return 0; } };
struct D : A {};
static_assert(pick(D{}, 0) == 0 && pick(A{}, 0) == 0 && fr(A{}, 0) == 1, "");
int main() { return pick(D{}, 0); }
