// An implicit or defaulted move calls the constructor or assignment that overload resolution chooses for each base and member ([class.copy.ctor]/14):
// a constructor template's specialization where the class declares `X(const X &)` alone, so the owner's move is not trivial. The bytes had been
// copied (cpp-implicit-move-1224). A constraint that fails, a move constructor of its own, or `T &` leaves it as it was.
extern "C" int printf(const char *, ...);
#define Q(T) printf("%s %d%d%d%d%d\n", #T, __is_trivially_copyable(T), __is_trivial(T), __is_trivially_constructible(T, T &&), __is_trivially_constructible(T, const T &), __is_trivially_assignable(T &, T &&))
struct Tm { int v; Tm(int k) : v(k) { } Tm(const Tm &) = default; Tm &operator=(const Tm &) = default; template <class T> Tm(T &&o) : v(o.v + 100) { } };
struct Am { int v; Am(int k) : v(k) { } Am(const Am &) = default; Am &operator=(const Am &) = default; template <class T> Am &operator=(T &&o) { v = o.v + 1000; return *this; } };
struct Ex { int v; Ex(int k) : v(k) { } Ex(const Ex &) = default; template <class T> explicit Ex(T &&o) : v(o.v + 200) { } };
template <class A, class B> struct same { static constexpr bool v = false; }; template <class A> struct same<A, A> { static constexpr bool v = true; };
struct Cn { int v; Cn(int k) : v(k) { } Cn(const Cn &) = default; template <class T> requires (!same<T, Cn>::v) Cn(T &&o) : v(o.v + 300) { } };
struct Gr { int v; Gr(int k) : v(k) { } Gr(const Gr &) = default; Gr(Gr &&) = default; template <class T> Gr(T &&o) : v(o.v + 400) { } };
struct Lr { int v; Lr(int k) : v(k) { } Lr(const Lr &) = default; template <class T> Lr(T &o) : v(o.v + 500) { } };
struct No { int v; No(int k) : v(k) { } template <class T> No(T &&o) : v(o.v + 600) { } };
struct HT { Tm t; }; struct HA { Am t; }; struct HE { Ex t; }; struct HC { Cn t; }; struct HG { Gr t; }; struct HGc { const Gr t; }; struct HL { Lr t; }; struct HN { No t; }; struct HB : Tm { HB(int k) : Tm(k) { } }; struct HR { Tm t[2]; };
struct HM { mutable Lr t; }; struct HMt { mutable Tm t; }; struct HD { Tm t; HD(int k) : t(k) { } HD(HD &&) = default; HD(const HD &) = default; }; struct HH { HT h; }; struct HNc { const No t; };
template <class H> void run(const char *n, H a) { H b(static_cast<H &&>(a)); H c(b); H d(static_cast<const H &>(b)); printf("%s %d %d %d\n", n, b.t.v, c.t.v, d.t.v); }
template <class H> int byval(H h) { return h.t.v; }
struct HR2 { Tm t[2]; HR2(HR2 &&) = default; HR2(int k) : t{Tm(k), Tm(k + 1)} { } }; struct Hc { const Tm t[2]; }; struct Em { template <class T> Em(T &&) { printf("E "); } Em() = default; Em(const Em &) = default; }; struct HEm : Em { int k = 3; };
// a union's move is deleted then and ignored for its trivial copy
union Ut { Tm t; int i; Ut(int k) : t(k) { } }; Ut fu(Ut u) { return u; }
int main() {
  Ut ua(4), ub(static_cast<Ut &&>(ua)); printf("%d %d %d\n", ub.t.v, fu(ub).t.v, __is_trivially_constructible(Ut, Ut));
  run("HT", HT{Tm(1)}); run("HA", HA{Am(1)}); run("HE", HE{Ex(1)}); run("HC", HC{Cn(1)}); run("HG", HG{Gr(1)}); run("HGc", HGc{Gr(1)}); run("HL", HL{Lr(1)}); run("HN", HN{No(1)}); run("HM", HM{Lr(1)}); run("HMt", HMt{Tm(1)}); run("HD", HD(1)); run("HNc", HNc{No(1)});
  HB b(1); HB b2(static_cast<HB &&>(b)); HR r{{Tm(1), Tm(2)}}; HR r2(static_cast<HR &&>(r)); HH h{{Tm(1)}}; HH h2(static_cast<HH &&>(h)); printf("%d %d %d %d\n", b2.v, r2.t[0].v, r2.t[1].v, h2.h.t.v);
  HA x{Am(1)}, y{Am(2)}; y = static_cast<HA &&>(x); HA z{Am(3)}; z = y; printf("%d %d\n", y.t.v, z.t.v); HT t{Tm(7)}; printf("%d %d\n", byval(t), byval(static_cast<HT &&>(t)));
  HR2 d(5); HR2 e(static_cast<HR2 &&>(d)); Hc k{{Tm(1), Tm(2)}}; Hc l(static_cast<Hc &&>(k)); HEm m; HEm n(static_cast<HEm &&>(m)); HEm o(n); printf("%d %d %d\n", e.t[1].v, l.t[1].v, n.k + o.k);
  Q(HT); Q(HA); Q(HC); Q(HG); Q(HL); Q(HN); Q(HB); Q(HR); Q(HD); Q(HH); Q(Tm); Q(Am);
}
