// std: gnu++20
// queue 872: a requires-clause in a declaration with several other parts
// text: {:ConceptDecl 1, :template 1}
template <class T> concept C = sizeof(T) == 4;
struct B { virtual int v() const noexcept { return 0; } virtual ~B() = default; bool operator==(const B &) const { return true; } };
template <class T> struct D : B
{
    T t{};
    int v() const noexcept override { return 1; }
    bool operator==(const D &) const requires C<T> = default;
    template <class U> void no(U) requires C<U> = delete;
    static constexpr int s(int a = 3) noexcept(sizeof(T) > 1) requires C<T> { return a; }
    [[nodiscard]] auto k() const & -> int requires (C<T> && sizeof(T) < 8) { return 4; }
};
int main()
{
    D<int> d, e;
    const B &b = d;
    return (b.v() != 1) + !(d == e) + (D<int>::s() != 3) + (d.k() != 4);
}
