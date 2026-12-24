// cpp-diff-3-1223: a constrained placeholder parameter, `I auto X`, `Same<int> auto X`, `I auto... Xs` ([temp.param]/4), choosing among
// overloads, and in a requirement naming a type.
extern "C" int printf(const char *, ...);
template <class T> struct tn { static constexpr int v = 50 + sizeof(T); };
template <> struct tn<int> { static constexpr int v = 1; }; template <> struct tn<char> { static constexpr int v = 2; };
template <> struct tn<short> { static constexpr int v = 3; };
template <> struct tn<unsigned long long> { static constexpr int v = 4; };
template <> struct tn<bool> { static constexpr int v = 5; }; template <> struct tn<unsigned> { static constexpr int v = 6; };
template <> struct tn<long> { static constexpr int v = 7; }; template <> struct tn<unsigned long> { static constexpr int v = 8; };
template <> struct tn<unsigned char> { static constexpr int v = 9; };
template <class T> struct tn<T *> { static constexpr int v = 100 + tn<T>::v; };
template <class T> struct tn<const T> { static constexpr int v = 200 + tn<T>::v; };
template <class T> struct tn<T &> { static constexpr int v = 400 + tn<T>::v; };
template <class T> concept I = requires(T a) { a % 2; }; template <class T> concept P = requires(T a) { *a; };
template <class T, class U> concept Same = __is_same(T, U); int gi = 3;
template <I auto X> struct CI { static constexpr int v = (int)X; }; template <I auto X> int f() { return 1; }
template <P auto X> int f() { return 2; } template <class T> int f() { return 3; }
template <Same<char> auto X> int s() { return 1; } template <Same<int> auto X> int s() { return 2; }
template <auto X> requires (sizeof(X) == 1) int q() { return 1; } template <auto X> requires (sizeof(X) > 1) int q() { return 2; }
template <I auto... Xs> int n() { return sizeof...(Xs); } template <P auto... Xs> int n() { return -1; }
template <class T> concept HasCI = requires { typename CI<T{}>; };
int main() {
  printf("%d %d %d\n", CI<4>::v, CI<'a'>::v, CI<true>::v); printf("%d %d %d\n", f<4>(), f<&gi>(), f<int>());
  printf("%d %d\n", s<'a'>(), s<1>()); printf("%d %d\n", q<'a'>(), q<1>());
  printf("%d %d %d\n", n<1, 'a'>(), n<&gi, &gi>(), HasCI<int>); }
