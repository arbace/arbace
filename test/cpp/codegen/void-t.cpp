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
// (an operand found through a class template's instance, a pointer to member of a type that is no class, a lambda's by-value parameter)
template <class T> struct Box { T *p; }; template <class T> struct Neg { T operator-() const { return T(); } }; struct NoCopy { NoCopy() {} NoCopy(const NoCopy &) = delete; };
#define X(n, ...) template <class T, class = void> struct n : std::false_type {}; template <class T> struct n<T, std::void_t<decltype(__VA_ARGS__)>> : std::true_type {};
X(neg, -std::declval<T>()) X(mem, std::declval<int T::*>()) X(lam, [](T) { return 1; }) X(inv, ~std::declval<T>())
template <class T> int g(int T::*) { return 1; } template <class T> int g(...) { return 0; }
#define V(n) printf(#n " %d%d%d%d%d\n", (int)n<int>::value, (int)n<int *>::value, (int)n<Box<int>>::value, (int)n<Neg<int>>::value, (int)n<NoCopy>::value)
void operands() { V(neg); V(mem); V(lam); V(inv); printf("%d%d%d\n", g<int>(0), g<NoCopy>(0), g<int *>(0)); }
int main() {
  L(int *, int *); L(int *, int); L(void *, int); L(A, int); L(S, int); L(S, S); L(int, double); L(int *, double);
  L(double, int *); L(const int, int); L(int *, const int *); operands(); }
