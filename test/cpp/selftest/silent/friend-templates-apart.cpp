extern "C" int printf(const char *, ...);
// cx2-friend-decltype-1225: friends that are other templates than the namespace's of the name: by the head, a constraint, the return type alone, the list
namespace n { struct B {}; template <class T> int s1(T, int) { return 1; } template <int N, class T> int s2(T) { return 2; } template <class T> int s3(T *, long) { return 3; }
template <class T> concept Big = sizeof(T) > 100;
template <class T> requires Big<T> int s4(T) { return 4; }
template <class T> requires Big<T> int s6(T); template <class T> requires Big<T> int s7(T); template <class T> requires Big<T> int s11(T); template <class T> long s8(T); template <int N> int s9(struct A); template <class T> int s10(T, int);
struct A { template <class T> friend int s6(T); template <class Q> friend int s7(Q) { return 17; } template <class T> friend int s11(T) { return 27; } template <class Q> friend int s10(Q, long) { return 20; } template <class T> friend char s8(T); template <class T> friend int s9(A); template <class T> friend int s1(T, long); template <class T> friend int s2(T); template <class T> friend int s3(T, long); template <class T> friend int s4(T); template <class T> requires Big<T> friend int s4(T); };
template <class T> int s1(T, long) { return 11; } template <class T> int s2(T) { return 12; } template <class T> int s3(T, long) { return 13; } template <class T> int s4(T) { return 14; } template <class T> int s10(T, int) { return 10; } }
struct C : n::A { char c[200]; };
int main() { n::A a; printf("%d %d %d %d %d %d %d\n", s1(a, 1), s1(a, 1L), s2(a), s3(a, 1L), s3(&a, 1L), s4(a), s4(C()));
  auto q = [](auto x) { return requires { s6(x); } * 100 + requires { s8(x); } * 10 + requires { s9<int>(x); }; }; printf("%d ", [](auto y) { return requires { n::s7(y); } * 10 + requires { n::s11(y); }; }(5)); printf("%d %d %d %d %d\n", s11(a), s7(a), q(a), s10(a, 1L), n::s10(5, 1L)); }
