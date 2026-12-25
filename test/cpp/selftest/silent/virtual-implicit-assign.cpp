// cpp-implicit-three-1225: an implicit assignment operator overrides a base's virtual function of its name and parameter list ([class.virtual]/2), virtual then
extern "C" int printf(const char *, ...);
struct T { int k; T(int k = 0) : k(k) {} T(const T &) = default; T &operator=(const T &o) { k = o.k; printf("copy%d ", k); return *this; } T &operator=(T &&o) { k = o.k; o.k = 0; printf("move%d ", k); return *this; } };
struct D; struct B { int b = 1; virtual ~B() {} virtual B &operator=(const D &) { printf("B's "); return *this; } B &operator=(const B &) = default; };
struct D : B { T t{3}; }; struct E : D { T e{4}; };
struct M; struct Bm { virtual Bm &operator=(M &&) { printf("Bm's "); return *this; } virtual int last() { return 7; } Bm &operator=(const Bm &) = default; }; struct M : Bm { T t{5}; };
struct P; struct Bp { virtual void one() {} virtual Bp &operator=(const P &) = 0; Bp &operator=(const Bp &) = default; virtual int last() { return 8; } }; struct P : Bp { T t{6}; };
struct Q; struct Pad { long pad = 9; virtual ~Pad() {} }; struct Bq { int q = 2; virtual Bq &operator=(const Q &) { printf("Bq's "); return *this; } Bq &operator=(const Bq &) = default; }; struct Q : Pad, Bq { T t{10}; };
struct R; struct Br { virtual Br &operator=(R &) { printf("Br's "); return *this; } Br &operator=(const Br &) = default; }; struct R : Br { T t{11}; };
struct V; struct Bv { virtual Bv &operator=(const V &) { printf("Bv's "); return *this; } Bv &operator=(const Bv &) = default; }; struct V : virtual Bv { T t{12}; };
struct U; struct Bu { virtual Bu &operator=(const U &) { printf("Bu's "); return *this; } virtual Bu &operator=(U &&) { printf("Bu's move "); return *this; } Bu &operator=(const Bu &) = default; }; struct U : Bu { T t{13}; };
struct W; struct Bw { virtual Bw &operator=(const W &) { printf("Bw's "); return *this; } virtual Bw &operator=(W &&) { printf("Bw's move "); return *this; } Bw &operator=(const Bw &) = default; }; struct W : Bw { T t{14}; W() {} W(const W &) = default; ~W() {} };
struct X; struct Bx { virtual Bx &operator=(const X &) const { printf("Bx's const "); return const_cast<Bx &>(*this); } Bx &operator=(const Bx &) = default; Bx() {} Bx(const Bx &) {} }; struct X : Bx { T t{15}; };
template <class A> struct Bt { virtual Bt &operator=(const A &) { printf("Bt's "); return *this; } Bt &operator=(const Bt &) = default; }; template <class A> struct Dt : Bt<Dt<A>> { T t{16}; };
struct K; struct Bk { virtual Bk &operator=(const K &) = delete; Bk &operator=(const Bk &) = default; }; struct K : Bk { const int n = 17; };
int main() {
  { K k; printf("%d\n", k.n); }
  { D d, s; s.t.k = 33; B &r = d; r = s; printf("%d\n", d.t.k); } { E d; D s; s.t.k = 34; B &r = d; r = s; printf("%d %d\n", d.t.k, d.e.k); }
  { M d, s; s.t.k = 35; Bm &r = d; r = static_cast<M &&>(s); printf("%d %d %d\n", d.t.k, s.t.k, r.last()); }
  { P d, s; s.t.k = 36; Bp &r = d; r = s; printf("%d %d\n", d.t.k, r.last()); }
  { Q d, s; s.t.k = 37; s.q = 5; Bq &r = d; r = s; printf("%d %d %ld\n", d.t.k, d.q, d.pad); }
  { R d, s; s.t.k = 38; Br &r = d; r = s; printf("%d\n", d.t.k); }
  { V d, s; s.t.k = 39; Bv &r = d; r = s; printf("%d\n", d.t.k); }
  { U d, s; s.t.k = 40; Bu &r = d; r = s; printf("%d ", d.t.k); r = static_cast<U &&>(s); printf("%d %d\n", d.t.k, s.t.k); }
  { W d, s; s.t.k = 41; Bw &r = d; r = s; printf("%d ", d.t.k); r = static_cast<W &&>(s); printf("%d %d\n", d.t.k, s.t.k); }
  { X d, s; s.t.k = 42; const Bx &r = d; r = s; printf("%d\n", d.t.k); }
  { Dt<int> d, s; s.t.k = 43; Bt<Dt<int>> &r = d; r = s; printf("%d\n", d.t.k); }
  printf("%d%d%d\n", __is_abstract(P), __is_trivially_assignable(D &, const D &), __is_assignable(D &, const D &));
}
