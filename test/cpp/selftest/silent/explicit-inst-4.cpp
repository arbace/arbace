// cpp-explicit-inst-1224: explicit instantiations with written arguments: expressions, function types, decltypes, operators' (ab0c's reading); the names as clang++ 23's
enum class En { a, b }; enum Eo { oa = 3 }; int gx; void gf(int); struct Lit { int a; };
template <class T> struct C { using value_type = T; typedef T *pointer; void set(value_type) {} value_type get() const { return value_type(); } pointer pt(pointer p) { return p; } C &self() & { return *this; } C &&self() && { return (C &&)*this; } template <class U> C(U) {} C() {} template <class U> operator U *() const { return nullptr; } template <class U> U operator()(U u) { return u; } static inline T si = 1; static constexpr T sc = 2; static void st(T) {} struct In { void f(T) {} }; void va(const char *, ...) {} void ex() noexcept(sizeof(T) > 2) {} T &operator*() const; C &operator++() { return *this; } C operator++(int) { return *this; } T *operator->() { return nullptr; } void ar(T (&)[3]) {} void fp(int (*)(T)) {} void mp(int C::*) {} T vm(T) volatile { return 1; } friend void fr(C) {} };
template <class T> T &C<T>::operator*() const { static T t; return t; }
template <int N> int v7 = N; template <En E> int ve() { return 0; } template <int *P> int vp() { return *P; } template <auto F> void vf() {} template <Lit L> int vl() { return L.a; } template <bool B> int vb() { return B; } template <class T> void ty() {} template <class T, class U = T> U du(T) { return U(); } template <class T, T V> T tv() { return V; }
template <class T> int sp(T) { return 1; } template <> int sp(int) { return 2; } template <class T, class... R> int pk(T, R...) { return 1; } template <class T> int ov(T) { return 1; } template <class T> int ov(T *) { return 2; } template <class T> void ne(T) noexcept(sizeof(T) > 2) {} template <class T> int dc(T, decltype(sizeof(0))) { return 0; }
template void vf<&gf>();
template int vl<Lit{4}>();
template int vb<(sizeof(int) == 4)>();
template void ty<int (int)>();
template void ty<void (*)(int, char)>();
template char C<int>::operator()<char>(char);
template void ty<decltype(1)>();
namespace n{template<class T>struct Q{T v;template<class U>Q operator+(U u){return Q{T(v+u)};}template<class U>bool operator<(U){return true;}template<class U>U operator[](U u){return u;}template<class U>void operator<<(U){}template<class U>U*operator->*(U u){return nullptr;}};template<class T>int operator-(Q<T>,int){return 1;}template<char C,class T>int operator%(Q<T>,int){return C;}}
template n::Q<int> n::Q<int>::operator+<char>(char);template bool n::Q<int>::operator< <long>(long);template long n::Q<int>::operator[]<long>(long);template void n::Q<int>::operator<< <int>(int);template int*n::Q<int>::operator->*<int>(int);
template int n::operator-<int>(n::Q<int>,int);template int n::operator%<'>',int>(n::Q<int>,int);template<auto V>struct A{static int f(){return 1;}};template int A<'x'>::f();template<class T>T tq(T t){return t;}template decltype(1+2) tq<decltype(1+2)>(decltype(1+2));int main(){}
