// cpp-explicit-inst-1224: explicit instantiations with written arguments: expressions, function types, decltypes, operators' (ab0c's reading); the names as clang++ 23's
typedef unsigned long size_type;
using I = int;
struct Out { struct In { template <class T> void m(T); template <class T> struct Q { void q(T); static T s; template <class U> int z(U) const; }; }; };
template <class T> void Out::In::m(T) {}
template <class T> void Out::In::Q<T>::q(T) {}
template <class T> T Out::In::Q<T>::s = 3;
template <class T> template <class U> int Out::In::Q<T>::z(U) const { return 1; }
template <class T> T a1(T, size_type) { return T(); }
template <class T> int a2(T, int = 5) { return 0; }
template <class T> void a3(T) noexcept {}
template <class T> auto a4(T t) -> decltype(t + 1) { return t; }
template <class T> auto a5(T t) { return t; }
namespace n { template <class T> void u(T) {} template <class T> struct C { void f(); }; template <class T> void C<T>::f() {} inline namespace v1 { template <class T> void w(T) {} } }
using n::u;
using n::C;
namespace n { template void u(char); template void u<long>(long); }
namespace al = n;
template <class T> [[nodiscard]] int b1(T) { return 1; }
template <class T> int b2(T) { return 1; } extern template int b2(int);
template <class T> struct E1 { int g() { return 1; } static int sd; int h() const; operator T() const { return T(); } T operator[](int) { return T(); } ~E1() {} E1() {} E1 &operator=(const E1 &) { return *this; } };
template <class T> int E1<T>::sd = 4;
template <class T> int E1<T>::h() const { return 2; } extern template struct E1<int>;
template <class T, int N> void c1(T (&)[N]) {}
template <class T> void c2(T *, const T &) {}
template <class T> void c3(void (*)(T)) {}
template <class... T> void c4(T...) {}
template <template <class> class X> void c5(X<int>) {}
template <auto V> int c6() { return V; }
template <int N> int c7() { return N; }
template <class T> bool operator==(const E1<T> &, const E1<T> &) { return true; }
template <class T> int operator<(const E1<T> &, int) { return 1; }
template <class T> void operator<<(E1<T> &, T) {}
template <class T> T d1 = T(5);
template <class T> const T d2 = T(5);
namespace n { template <class T> T d3 = 6; }
template <class T> constexpr T d4 = T(7);
template <class T> T d5[2] = {};
template <class T> T *d6 = nullptr;
template <class T> requires (sizeof(T) > 1) void e2(T) {}
template <class T> concept Big = sizeof(T) > 2;
template <Big T> void e3(T) {}
void e4(Big auto) {}
void e5(auto x) {}
template <class T> static void s1(T) {}
template <class T> inline void s2(T) {}
template <class T> constexpr int s3(T) { return 2; }
template auto a4<char>(char) -> decltype(char() + 1);
template int c6<'c'>();
template int c7<(3 > 2)>();
template int c7<sizeof(int)>();
int main() {}
