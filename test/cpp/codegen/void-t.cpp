// cpp-diff-2-1223: an ill-formed operand of decltype takes a partial specialization out, [temp.deduct]/8, [temp.spec.partial.match]: void_t of it
// had matched for every type; the other ways to ask the same beside it.
#include <type_traits>
#include <utility>
extern "C" int printf(const char *, ...);
struct A {}; enum class S { s0 };
template <class T, class U, class = void> struct p1 : std::false_type {};
template <class T, class U> struct p1<T, U, std::void_t<decltype(std::declval<T>() + std::declval<U>())>> : std::true_type {};
template <class T, class U, class = void> struct p2 : std::false_type {};
template <class T, class U> struct p2<T, U, decltype(void(std::declval<T>() + std::declval<U>()))> : std::true_type {};
template <class T, class U> auto p3(int) -> decltype(std::declval<T>() + std::declval<U>(), std::true_type{});
template <class T, class U> std::false_type p3(...);
template <class T, class U, class = decltype(std::declval<T>() + std::declval<U>())> std::true_type p4(int);
template <class T, class U> std::false_type p4(...);
template <class T, class U> concept p5 = requires(T t, U u) { t + u; };
template <class T, class U> auto p6(T *t, U *u, int) -> decltype(*t + *u, 1) { return 1; }
template <class T, class U> int p6(T *, U *, ...) { return 0; }
template <class T, class = void> struct i1 : std::false_type {};
template <class T> struct i1<T, std::void_t<decltype(++std::declval<T &>())>> : std::true_type {};
template <class T, class U, class = void> struct c1 : std::false_type {};
template <class T, class U> struct c1<T, U, std::void_t<decltype(static_cast<T>(std::declval<U>()))>> : std::true_type {};
#define L(T, U) printf("%d%d%d%d%d%d %d %d  " #T " " #U "\n", (int)p1<T, U>::value, (int)p2<T, U>::value, (int)decltype(p3<T, U>(0))::value, (int)decltype(p4<T, U>(0))::value, (int)p5<T, U>, p6((T *)0, (U *)0, 0), (int)i1<T>::value, (int)c1<T, U>::value)
int main() {
  L(int *, int *); L(int *, int); L(void *, int); L(A, int); L(S, int); L(S, S); L(int, double); L(int *, double);
  L(double, int *); L(const int, int); L(int *, const int *); }
