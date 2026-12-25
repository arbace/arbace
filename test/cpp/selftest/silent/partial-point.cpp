// A template asks a trait whose partial specialization, declared later, names what is declared after the asker: [temp.spec.partial.match] with
// the partial specialization's own names, [temp.nondep]; the primary's answer before (cpp-tuple-point-1225).
extern "C" int printf(const char *, ...);
template <class T, T v> struct ic { static constexpr T value = v; };
template <class...> using vt = void;
template <class T, class = void> struct tr { static constexpr int value = 1; };
template <class T, int N = tr<T>::value> using al = ic<int, N>;
template <class T, int N = tr<T>::value> struct cl { static constexpr int v = N; };
template <class T> constexpr int vv = tr<T>::value;
template <class T> struct ms { static constexpr int v = tr<T>::value; enum { e = tr<T>::value }; int a[tr<T>::value]; };
template <class T> int fd(T, int n = tr<T>::value) { return n; }
template <class T, int N = tr<T>::value> int fn(T) { return N; }
template <class T> auto fr(T) -> ic<int, tr<T>::value> { return {}; }
template <class T> concept big = tr<T>::value > 1;
template <class T> int cn(T) { return 0; }
template <big T> int cn(T) { return 9; }
template <class T> struct ex { ex() noexcept(tr<T>::value == 2) {} };
template <class T> struct G { T x; };
template <class T> struct H { T x; };
struct K { using later = int; };
template <class T> using lat = typename T::later;
template <class T> struct tr<G<T>> { static constexpr int value = 2; };
template <class T> struct tr<const G<T>> { static constexpr int value = 3; };
template <> struct tr<H<int>> { static constexpr int value = 4; };
template <class T> struct tr<T, vt<lat<T>>> { static constexpr int value = 5; };
template <class T> void all(const char *n) { T t{}; printf("%s %d %d %d %d %d %d %d %d %d %d %d\n", n, al<T>::value, cl<T>::v, vv<T>, ms<T>::v, (int)ms<T>::e, (int)(sizeof(ms<T>) / 4), fd<T>(t), fn<T>(t), decltype(fr<T>(t))::value, cn<T>(t), (int)noexcept(ex<T>())); }
int main() { all<G<int>>("G"); all<H<int>>("H"); all<H<char>>("Hc"); all<K>("K"); printf("%d %d %d %d\n", al<const G<char>>::value, cl<const G<char>>::v, vv<const G<char>>, ms<const G<char>>::v); }
