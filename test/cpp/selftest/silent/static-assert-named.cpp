// cpp-static-assert-1224: false ones in specializations only named, whose definitions nothing needs, [temp.inst]/2
extern "C" int printf(const char *, ...);
template <class T> struct Never { static_assert(sizeof(T) == 99); T k; static int f(); }; Never<int> *np; Never<char> &(*fp)(Never<long>);
template <class T> struct Out { Never<T> n; int v; }; Out<int> *op;
template <class T> struct Has { static constexpr int v = 3; }; template <class T> void dep() { static_assert(Has<T>::v == 3); }
template <class T, int N> struct Arr { static_assert(N > 0, "positive"); T d[N]; template <int I> T &get() { static_assert(I < N); return d[I]; } };
template <bool B> struct Sel { static_assert(B); }; template <class T> using Al = Sel<sizeof(T) == 4>; Al<char> *ap; Al<int> ai;
int main() { dep<int>(); Arr<int, 3> a{{1, 2, 3}}; extern Never<int> en; (void)np; printf("%d %d %d\n", a.get<2>(), (int)sizeof ai, op == nullptr); }
