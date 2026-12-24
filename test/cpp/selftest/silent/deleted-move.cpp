// An implicit or defaulted move that is defined as deleted is ignored and the copy is taken ([class.copy.ctor]/10, [class.copy.assign]/7): a member
// beside a base whose move is deleted had been moved from, `h = mv(g)` refused, and a class passed by address where both compilers use a
// register. An assignment is by each member's own, at any depth (cpp-implicit-move-1224; a58e's c, d and e among them).
extern "C" int printf(const char *, ...); template <class T> constexpr T &&mv(T &x) { return static_cast<T &&>(x); }
struct Dm{int v=1;Dm()=default;Dm(const Dm&)=default;Dm(Dm&&)=delete;};
struct A{Dm m;};struct B:Dm{};struct C{Dm m[2];};struct W{Dm m;W()=default;W(const W&)=default;};
int fa(A a){return a.m.v;}int fb(B a){return a.v;}int fc(C a){return a.m[1].v;}int fw(W a){return a.m.v;}int fd(Dm a){return a.v;}
namespace n_c {
struct Bd{int v=1;Bd()=default;Bd(const Bd&)=default;Bd&operator=(const Bd&){printf("b= ");return *this;}Bd&operator=(Bd&&)=delete;};
struct D1:Bd{int k=2;};struct D2{Bd b;int k=3;};
void run(){D1 g,h;h=mv(g);D2 i,j;i=mv(j);printf("%d %d\n",h.k,i.k);}
}
namespace n_e {
struct T1{int v=1;T1()=default;T1(const T1&)=default;template<class T>T1(T&&o):v(9){printf("T ");}};
struct Bd{int v=1;Bd()=default;Bd(const Bd&o):v(o.v){printf("bc ");}Bd(Bd&&)=delete;};
struct D1:Bd{T1 t;};struct D2{Bd b;T1 t;};struct D3{T1 t;Bd b[2];};
struct Mv{int v=1;Mv()=default;Mv(const Mv&o):v(o.v){printf("mc ");}Mv(Mv&&o):v(o.v){printf("mm ");}};struct D4:Bd{Mv m;};struct D5{Mv m;Bd b;};
void run(){D1 a;D1 b(mv(a));printf("%d\n",b.t.v);D2 c;D2 d(mv(c));printf("%d\n",d.t.v);D3 e;D3 f(mv(e));printf("%d\n",f.t.v);D4 g;D4 h(mv(g));printf("\n");D5 i;D5 j(mv(i));printf("\n");}
}
namespace n_n1 {
struct Am { int v; Am(int k) : v(k) { } Am(const Am &) = default; Am &operator=(const Am &) = default; template <class T> Am &operator=(T &&o) { v = o.v + 1000; return *this; } };
struct X { Am a; int k; }; struct Y { X x; int j; }; struct Z { Y y[2]; }; struct Em { mutable Am m; int k; }; struct Ex { Em e; };
struct Pm { int v; Pm(int k) : v(k) { } Pm(const Pm &o) : v(o.v + 1) { printf("pc "); } Pm &operator=(const Pm &o) { v = o.v + 2; printf("p= "); return *this; } private: Pm(Pm &&) = default; Pm &operator=(Pm &&) = default; };
struct Hp { Pm p; Am a; }; struct Dd { Dd() { } Dd(const Dd &) { printf("dc "); } Dd(Dd &&) = delete; Dd &operator=(const Dd &) { printf("d= "); return *this; } Dd &operator=(Dd &&) = delete; };
struct Df { Dd d; int i = 1; Df() = default; Df(const Df &) = default; Df(Df &&) = default; Df &operator=(const Df &) = default; Df &operator=(Df &&) = default; }; struct Lk { Df f; Df g[2]; }; Lk mk() { Lk l; return l; } Df th(Df d) { return d; }
void run() { Y y{{Am(1), 2}, 3}, z{{Am(4), 5}, 6}; y = mv(z); printf("%d %d\n", y.x.a.v, y.j); y = z; printf("%d\n", y.x.a.v); Z a{{y, z}}, b{{z, y}}; a = mv(b); printf("%d %d\n", a.y[0].x.a.v, a.y[1].x.a.v);
  Em e{Am(1), 2}, f{Am(3), 4}; const Em &cf = f; e = cf; printf("%d\n", e.m.v); Ex g{e}, h{f}; g = static_cast<const Ex &>(h); printf("%d\n", g.e.m.v); g = mv(h); printf("%d\n", g.e.m.v);
  Hp p{Pm(1), Am(2)}; Hp q(mv(p)); q = mv(p); printf("%d %d\n", q.p.v, q.a.v); Df d; Df d2(mv(d)); d2 = mv(d); printf("|"); Lk l; Lk m(mv(l)); m = mv(l); printf("|"); Lk n = mk(); printf("|"); Df w = th(mv(d)); printf("\n"); auto lam = [d] { return d.i; }; auto l2 = mv(lam); printf("%d\n", l2()); }
}
int main() { A a;B b;C c;W w;Dm d;printf("%d%d%d%d%d\n",fa(a),fb(b),fc(c),fw(w),fd(d)); n_c::run(); n_e::run(); n_n1::run(); }
