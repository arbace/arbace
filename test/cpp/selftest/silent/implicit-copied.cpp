struct No { int k; No(int k = 0) : k(k) {} No(No &&) = default; No &operator=(No &&) = default; };
template <class T, class U> requires requires(U &&u) { T((U &&)u); } int mk(T *, U &&) { return 1; }
template <class T> struct Vec { T *p = 0; Vec() {} Vec(const Vec &o) { mk(p, *o.p); } Vec(Vec &&o) noexcept : p(o.p) {} ~Vec() {} };
struct H { Vec<No> v; };
int main() { H h; H g(h); return g.v.p != 0; }
