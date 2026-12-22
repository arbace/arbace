// std: gnu++20
// text: {:explicit 4}
struct E {
    int n;
    explicit(false) E(int x) : n(x) {}
    explicit(sizeof(int) == 4) E(char *p) : n(9) {}
    explicit(sizeof(int) == 4) operator bool() const { return n; }
    explicit E(long x);
};
E::E(long x) : n(static_cast<int>(x)) {}
template <typename T> struct W { T v; explicit(sizeof(T) > 4) W(T x) : v(x) {} };
int f(E e) { return 0; }
int f(...) { return 1; }
int k(W<int> w) { return 0; }
int k(...) { return 1; }
int h(W<long> w) { return 1; }
int h(...) { return 0; }
int main() { E e(3l); return f(3) + k(3) + h(3l) + (e ? 0 : 1); }
