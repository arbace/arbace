// A friend function template whose signature names its class's private members, called in a partial specialization's arguments: it has access.
template <class T, class = void> struct has { static constexpr int v = 0; };
class A { typedef int X; template <class T> friend typename T::X pick(T); public: A() {} };
template <class T> typename T::X pick(T) { return 1; }
template <class T> struct has<T, decltype(void(pick(T())))> { static constexpr int v = 1; };
template <class T, class = void> struct hat { static constexpr int v = 0; };
class B { static int s() { return 1; } template <class T> friend auto pack(T) -> decltype(T::s()); public: B() {} };
template <class T> auto pack(T) -> decltype(T::s()) { return T::s(); }
template <class T> struct hat<T, decltype(void(pack(T())))> { static constexpr int v = 1; };
static_assert(has<A>::v == 1 && has<B>::v == 0 && hat<B>::v == 1 && hat<A>::v == 0);
int main() {}
