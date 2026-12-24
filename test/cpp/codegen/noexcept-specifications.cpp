// cpp-requires-1224: a member's noexcept(e) is judged when the outermost open class is finished, [class.mem.general]/7 ('b' declared after
// 'a', sizeof the class, a nested class's), and an implicit or defaulted function's specification is its subobjects', [except.spec]/7-11.
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept;
struct S { void a() noexcept(noexcept(b())); void b() noexcept; void c() noexcept(sizeof(S) == 8); void d() noexcept(noexcept(e())); void e(); int x, y; };
template <class T> struct A { void a() noexcept(noexcept(b())); void b() noexcept; void c() noexcept(sizeof(A) == 2 * sizeof(T)); void sw(A &o) noexcept(noexcept(dv<A &>().mv(o))); void mv(A &) noexcept; T x, y;
  template <class U> void m(U) noexcept(noexcept(b()) && sizeof(U) == 4); A() noexcept(noexcept(init())); static void init() noexcept; A(A &&) noexcept(v); static constexpr bool v = sizeof(T) == 4; A &operator=(A &&) noexcept(noexcept(b())); };
template <class T> struct Q { T t; Q(Q &&) = default; Q() = default; }; struct Thr { Thr(); Thr(Thr &&); };
struct N { struct I { int i = 3; I() noexcept(noexcept(N::z())); }; static void z() noexcept; void w() noexcept(noexcept(I())); };
int main() { S s; A<int> a; N n; (void)sizeof(s); printf("%d%d%d%d ", noexcept(dv<S>().a()), noexcept(dv<S>().c()), noexcept(dv<S>().d()), noexcept(dv<S>().b()));
  printf("%d%d%d%d%d%d%d%d ", noexcept(dv<A<int>>().a()), noexcept(dv<A<int>>().c()), noexcept(dv<A<int>>().sw(dv<A<int> &>())), noexcept(dv<A<int>>().m(1)), noexcept(dv<A<int>>().m('c')), noexcept(A<int>()), noexcept(A<int>(dv<A<int>>())), noexcept(dv<A<int> &>() = dv<A<int>>()));
  printf("%d%d%d%d%d\n", noexcept(Q<int>(dv<Q<int>>())), noexcept(Q<Thr>(dv<Q<Thr>>())), noexcept(Q<Thr>()), noexcept(N::I()), noexcept(dv<N>().w())); }
template <class T> void A<T>::a() noexcept(noexcept(b())) {} template <class T> A<T>::A() noexcept(noexcept(init())) {} N::I::I() noexcept(noexcept(N::z())) {}
template <class T> void A<T>::init() noexcept {} void S::a() noexcept(noexcept(b())) {} void S::b() noexcept {}
