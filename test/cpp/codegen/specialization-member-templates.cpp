// cpp-owed-2-1225: a member template of a partial or an explicit specialization alone, A<char *, 2>::K<int>, its < an argument list's
extern "C" int printf(const char *, ...);
template <class T, int N> struct A { }; template <class T> struct A<T *, 2> { template <class U> struct K; template <class U> static int f(U u) { return sizeof(T) + u; } template <class U> static const int v = sizeof(U); int k; }; template <class T> template <class U> struct A<T *, 2>::K { T t; U u; int N = 9; static int g() { return sizeof(U); } };
template <> struct A<int, 1> { template <class U> struct K { U u[3]; }; static const int c = 4; template <class U> using al = U *; template <int I> static int h() { return I; } };
template <class T> int q(T) { return A<T *, 2>::template K<short>::g() + sizeof(typename A<T *, 2>::template K<T>) + A<int, 1>::h<5>(); }
int main() { A<char *, 2>::K<int> a{'c', 2}; printf("%d %d %d %d %d ", (int)sizeof(A<char *, 2>::K<int>), a.N, A<char *, 2>::f<long>(3), A<char *, 2>::v<double>, A<char *, 2>::K<short>::g()); int z = 1; A<int, 1>::al<int> p = &z; printf("%d %d %d %d %d\n", (int)sizeof(A<int, 1>::K<int>), A<int, 1>::c < 5, *p, A<int, 1>::h<7>(), q(1L)); }
