// std: gnu++20
// queue 872: requires-clauses at each place a declaration has one: which function or class is chosen depends on it
// text: {:ConceptDecl 1, :template 10, :requires 8, :CXXDeductionGuideDecl 1, :VarTemplatePartialSpecializationDecl 1, :lambda 2}
template <class T> concept C = sizeof(T) > 4;
template <class T> int after(T) requires C<T> { return 1; }
int after(...) { return 0; }
template <class T> requires C<T> int before(T) { return 1; }
template <class T> int before(T) { return 2; }
template <C T> int param(T) { return 1; }
template <class T> int param(T) { return 2; }
int cauto(C auto) { return 1; }
int cauto(auto) { return 2; }
int lone(auto a) requires C<decltype(a)> { return 1; }
int lone(auto) { return 2; }
template <class T> auto trail(T) noexcept -> int requires C<T>;
template <class T> auto trail(T) noexcept -> int { return 2; }
template <class T> auto trail(T) noexcept -> int requires C<T> { return 1; }
template <class T> struct P { static const int v = 0; };
template <class T> requires C<T> struct P<T> { static const int v = 1; };
template <class T> requires C<T *> struct P<T *> { static const int v = 2; };
template <class T> struct M
{
    int n;
    M() : n(0) { }
    M(int) requires C<T> : n(1) { }
    M(int) : n(2) { }
    int m() requires C<T>;
    int m();
    template <class U> int t(U) requires C<U>;
    template <class U> int t(U);
    operator int() const requires C<T> { return 1; }
    operator int() const { return 2; }
    int operator-() const requires C<T> { return 1; }
    int operator-() const { return 2; }
    friend int fr(M, int) requires C<T> { return 1; }
    friend int fr(M, ...) { return 2; }
    M(const M &) = default;
    ~M() requires C<T> { }
    ~M() { }
};
template <class T> int M<T>::m() requires C<T> { return 1; }
template <class T> int M<T>::m() { return 2; }
template <class T> template <class U> int M<T>::t(U) requires C<U> { return 1; }
template <class T> template <class U> int M<T>::t(U) { return 2; }
template <class T> requires C<T> struct K { K(); ~K(); static int s; int k() const; enum E : int; };
template <class T> requires C<T> K<T>::K() { }
template <class T> requires C<T> K<T>::~K() { }
template <class T> requires C<T> int K<T>::s = 1;
template <class T> requires C<T> int K<T>::k() const { return s; }
template <class T> requires C<T> enum K<T>::E : int { e = 1 };
template <class T> struct G { int g; G(T, int) : g(sizeof(T)) { } G(T) : g(0) { } };
template <class T> G(T, int) -> G<char> requires C<T>;
template <class T> constexpr int var = 2;
template <class T> requires C<T> constexpr int var<T> = 1;
template <class T> requires C<T> using A = T;
template <class F> constexpr bool can = requires(F f) { f(1); };
int main()
{
    auto l = [](auto a) requires C<decltype(a)> { return 1; };
    auto q = []<class T> requires C<T> (T) { return 1; };
    A<long> one = 1;
    int r = 0;
    r += (after(1) != 0) + (after(1L) != 1) + (before(1) != 2) + (before(1L) != 1) + (param(1) != 2) + (param(1L) != 1);
    r += (cauto(1) != 2) + (cauto(1L) != 1) + (lone(1) != 2) + (lone(1L) != 1) + (trail(1) != 2) + (trail(1L) != 1);
    r += (P<int>::v != 0) + (P<long>::v != 1) + (P<int *>::v != 2);
    r += (M<int>(0).n != 2) + (M<long>(0).n != 1) + (M<int>().m() != 2) + (M<long>().m() != 1) + (M<int>().t(1) != 2) + (M<int>().t(1L) != 1);
    r += ((int) M<int>() != 2) + ((int) M<long>() != 1) + (-M<int>() != 2) + (-M<long>() != 1) + (fr(M<int>(), 0) != 2) + (fr(M<long>(), 0) != 1);
    r += (K<long>().k() != 1) + (K<long>::e != 1) + (var<int> != 2) + (var<long> != 1) + (G('a', 1).g != 1);
    r += (l(1L) != 1) + (q(1L) != 1) + (one != 1) + can<decltype(l)> + can<decltype(q)> + (G(1L, 1).g != 1);
    return r;
}
