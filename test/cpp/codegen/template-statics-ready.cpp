// cpp-loud-1224: a template's static members ready where an initializer names them, as g++ and clang++ have them (their order is not specified, [basic.start.dynamic]/3); an inline variable no expression names is initialized
extern "C" int printf(const char *, ...);
int f(const char *s, int x) { printf("%s ", s); return x; }
template <class T> struct S { static T v; static T w; static T z; static T &r; static inline T i = f("i", 3); }; template <class T> T S<T>::v = f("v", 5); template <class T> T S<T>::z = f("z", 5);
template <class T> T S<T>::w = f("w", 6) + S<T>::z; template <class T> T &S<T>::r = *new T(9); template <class T> T tv = f("tv", sizeof(T));
int h(); int a = f("a", 1); int u = S<int>::w; int b = f("b", 1); int c = tv<int> + tv<char> + S<short>::i + S<int>::r; inline int in = f("in", 1); int h() { return S<long>::v; } int d = f("d", h());
template <class T> struct Q { static T q; }; template <class T> T Q<T>::q = f("q", 20 + sizeof(T)); int e = f("e", 1); int l1 = [] { return Q<char>::q + 1; }(); struct N { int k = Q<short>::q; }; int g1 = f("g1", 1); N nn; template <class T> struct I { int k = Q<T>::q; };
int g2 = f("g2", 1); I<int> ii; int g3 = f("g3", 1); int l2 = []<class T>(T) { return Q<T>::q; }(1L); template <class T> struct X { static inline int m = f("X::m", 5); struct Y { static inline int n = f("X::Y::n", 6); int k; }; }; X<int>::Y y; int xm = X<long>::m;
template <class T> struct B { static T b; }; template <class T> T B<T>::b = f("b", 7); int bs() { static int z = B<long>::b; return z; } int b1 = bs(); int b2 = [] { static int z = B<char>::b; return z; }();
template struct S<long long>; struct P { static inline int m = f("m", 2); static inline const int k = 3; }; int last = f("last", 1); int main() { printf("\n%d %d %d %d\n", u, c, d, a + b + last); printf("%d %d %d %d %d %d\n", l1, nn.k, ii.k, l2, b1, b2); }
