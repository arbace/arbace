// std: gnu++20
// text: {:ConceptDecl 1, :empty 12}
int g = 0;
template <typename T, typename U> struct Same { static constexpr const bool value = false; };
template <typename T> struct Same<T, T> { static constexpr const bool value = true; };
template <class T> concept Int4 = sizeof(T) == 4;
struct V {
    int d[3];
    auto &at(int i) { return d[i]; }
    const auto &cat(int i) const { return d[i]; }
    auto *p() { return d; }
    const auto *cp() const { return d; }
    static auto &&x() { return static_cast<int &&>(g); }
    decltype(auto) y() { return (g); }
    auto plain() { return d[0]; }
    auto t() -> auto & { return g; }
    auto &operator[](int i) { return d[i]; }
    operator auto *() { return d; }
    auto &later();
    friend auto &first(V &v) { return v.d[0]; }
    [[nodiscard]] inline auto &m() { return g; }
};
auto &V::later() { return d[2]; }
template <typename T> struct W {
    T v;
    auto &ref();
    static const auto &fixed();
};
template <typename T> auto &W<T>::ref() { return v; }
template <typename T> const auto &W<T>::fixed() { static T s = 3; return s; }
template <typename T> auto *addr(T &x) { return &x; }
template <typename T> decltype(auto) same(T &&x) { return static_cast<T &&>(x); }
Int4 auto c1() { return 1; }
Int4 auto &c2() { return g; }
Int4 decltype(auto) c3() { return (g); }
__attribute__((noinline)) auto &c4() { return g; }
auto **c5() { static int *q = &g; return &q; }
extern "C++" auto &c6() { return g; }
int main() {
    V v{{1, 2, 3}};
    static_assert(Same<decltype(v.at(0)), int &>::value);
    static_assert(Same<decltype(v.cat(0)), const int &>::value);
    static_assert(Same<decltype(v.p()), int *>::value);
    static_assert(Same<decltype(v.cp()), const int *>::value);
    static_assert(Same<decltype(V::x()), int &&>::value);
    static_assert(Same<decltype(v.y()), int &>::value);
    static_assert(Same<decltype(v.plain()), int>::value);
    static_assert(Same<decltype(v.t()), int &>::value);
    static_assert(Same<decltype(W<int>::fixed()), const int &>::value);
    static_assert(Same<decltype(c1()), int>::value);
    static_assert(Same<decltype(c3()), int &>::value);
    static_assert(Same<decltype(c5()), int **>::value);
    auto l = [](int &x) -> auto & { return x; };
    l(v.d[1]) = 7;
    v.at(0) = 5;
    v.later() = 6;
    W<int> w{4};
    w.ref() = 8;
    *addr(g) = 1;
    same(g) += 1;
    c2() += 1;
    c4() += 1;
    c6() += 1;
    v.m() += 1;
    return v.d[0] == 5 && v[1] == 7 && first(v) == 5 && v.d[2] == 6 && w.v == 8 && g == 6 ? 0 : 1;
}
