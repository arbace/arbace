struct M { int i = 1; M() = default; M(M &&) = default; M(const M &) = delete; }; struct N { int i = 1; N() = default; N(const N &) = default; N(N &&) = delete; };
struct A { int x; }; struct B : A { }; struct P { char c; M m __attribute__((packed, aligned(4))); }; struct F { char c; M m; };
template <class T> T &&mv(T &x) { return static_cast<T &&>(x); }
void f(bool y, M &m, const M &cm, M &m2, N &n, const N &cn, A &a, const A &ca, B &b) { A &e = y ? ca : b; (void)e; }
int main() { }
// error: binding reference
