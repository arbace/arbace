// std: gnu++20
// text: {:type 1, :UnresolvedUsingValueDecl 2}
struct B1 { int a = 1; int f(int x) { return x; } int g(int x) { return x; } };
struct B2 { int b = 2; int f(long x) { return 20; } int g(long x) { return 30; } };
template <typename... B> struct V : B... {
    V() : B()... {}
    V(const B &... b) : B(b)... {}
    using B::f...;
    using B::g...;
};
int main() {
    V<B1, B2> v;
    V<B1, B2> w(B1{}, B2{});
    return v.f(5) == 5 && v.f(5l) == 20 && w.g(1l) == 30 && v.a + w.b == 3 ? 0 : 1;
}
