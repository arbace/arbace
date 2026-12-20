// std: gnu++20
// text: {:ConceptDecl 1, :restrict 1, :qualified-name 1}
struct Q {
    static constexpr const int v = 4;
    using X = int;
    int n;
    Q(int a) : n(a) {}
};
Q s(1);
template <typename T, typename U> concept Same = __is_same(T, U);
template <typename T, Same<typename T::X> U> struct R1 { U u; };
template <Same<const int> U> struct R2 { static constexpr const int v = 2; };
template <Same<unsigned long>... U> struct R3 { static constexpr const int v = sizeof...(U); };
template <typename T, int N> struct A { static constexpr const int v = 1; };
template <typename T> struct __attribute__((aligned(8))) A<T, 0> { static constexpr const int v = 2; };
template <typename T> struct alignas(sizeof(T) * 2) A<T, 2> { static constexpr const int v = 3; };
struct D : Q { D() : decltype(s)(5) {} };
struct M { int x; int g() __restrict { return x; } };
int main() {
    R1<Q, int> r{3};
    D d;
    M m{6};
    int *p = new int[]{1, 2};
    int q = p[1];
    delete[] p;
    decltype([](int a) { return a + 1; }) lam;
    return decltype(s)::v == 4 && r.u == 3 && R2<const int>::v == 2 && R3<unsigned long, unsigned long>::v == 2 && A<int, 0>::v == 2 && A<int, 2>::v == 3 && A<int, 1>::v == 1 && alignof(A<int, 0>) == 8 && d.n == 5 && m.g() == 6 && q == 2 && lam(1) == 2 ? 0 : 1;
}
