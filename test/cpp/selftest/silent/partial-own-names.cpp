// The names of a partial specialization's arguments, of a parameter's type and of a constraint mean what was declared before them, not what the
// asker sees: neither less, for an earlier one, nor more, m::pick for a later one (cpp-tuple-point-1225).
extern "C" int printf(const char *, ...);
template <class...> using vt = void;
template <class T, class = void> struct tr { static constexpr int value = 1; };
template <class T> struct ms { static constexpr int v = tr<T>::value; };
template <class T> struct G;
namespace n { struct A; template <class T> struct P; template <class T> using al = P<T>; int fwd(A *); }
template <class T> struct tr<G<T>> { static constexpr int value = 2; };
template <class T> struct tr<n::P<T *>> { static constexpr int value = 3; };
template <class T> struct tr<n::P<T &>, vt<typename T::x, decltype(n::fwd(static_cast<typename T::x *>(nullptr)))>> { static constexpr int value = 4; };
struct pick { static constexpr int k = 1; };
template <class T, int N> struct arr { };
namespace m { template <class T> struct tq { static constexpr int value = 10; };
  template <class T> struct tq<arr<T, pick::k>> { static constexpr int value = 20; };
  struct pick { static constexpr int k = 5; };
  template <class T> struct mq { static constexpr int v = tq<T>::value; }; }
template <class T> struct G { T x; }; namespace n { struct A { int i; }; template <class T> struct P { }; int fwd(A *); struct U { using x = A; }; }
struct out { template <class T> struct in { template <class U, class = void> struct q { static constexpr int v = 1; }; template <class U> struct q<U, vt<typename U::x>> { static constexpr int v = sizeof(T) + 1; };
  template <class U, int N = q<U>::v> static int f(U) { return N; } }; };
int main() { printf("%d %d %d %d %d\n", ms<G<int>>::v, ms<n::P<int *>>::v, ms<n::al<n::U &>>::v, ms<n::P<pick &>>::v, ms<int>::v); printf("%d %d\n", m::mq<arr<int, 1>>::v, m::mq<arr<int, 5>>::v);
  printf("%d %d\n", out::in<char>::f(n::U()), out::in<char>::f(1)); }
