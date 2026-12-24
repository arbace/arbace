// cpp-requires-1224: the nothrow traits of classes whose implicit and defaulted members call throwing ones, [except.spec]/7-11.
#include <type_traits>
extern "C" int printf(const char *, ...);
struct Thr { Thr(); Thr(const Thr &); Thr(Thr &&); Thr &operator=(const Thr &); Thr &operator=(Thr &&); bool operator==(const Thr &) const; };
struct Mv { Mv() noexcept; Mv(const Mv &); Mv(Mv &&) noexcept; Mv &operator=(const Mv &); Mv &operator=(Mv &&) noexcept; bool operator==(const Mv &) const noexcept; };
struct Bad { ~Bad() noexcept(false); }; struct Usr { ~Usr(); }; struct HB { Bad b[2]; }; struct HU { Usr u; ~HU(); };
template <class T> struct Q { T t; }; template <class T> struct P : T { int i; P() = default; P(const P &) = default; P(P &&) = default; P &operator=(const P &) = default; P &operator=(P &&) = default; bool operator==(const P &) const = default; };
struct M { Mv m[3]; Thr &r; M(M &&) = default; }; int g(); int h() noexcept; struct D1 { int i = g(); }; struct D2 { int i = h(); }; struct Inh : Mv { using Mv::Mv; Inh(int); };
struct Out { Out(); Out(Out &&) noexcept; Thr t; }; struct O2 { O2(); O2(O2 &&); int i; }; O2::O2(O2 &&) = default; struct V : virtual Thr {}; struct K { const Mv m; }; union U { int a; long b; };
template <class T> void s(const char *n) { printf("%s %d%d%d%d%d%d ", n, std::is_nothrow_default_constructible_v<T>, std::is_nothrow_copy_constructible_v<T>, std::is_nothrow_move_constructible_v<T>, std::is_nothrow_copy_assignable_v<T>, std::is_nothrow_move_assignable_v<T>, std::is_nothrow_destructible_v<T>); }
int main() { s<Thr>("Thr"); s<Mv>("Mv"); s<Bad>("Bad"); s<Usr>("Usr"); s<HB>("HB"); s<HU>("HU"); s<Q<Thr>>("QT"); s<Q<Mv>>("QM"); s<Q<Bad>>("QB"); s<Q<int>>("Qi"); printf("\n"); s<P<Thr>>("PT"); s<P<Mv>>("PM"); s<M>("M"); s<D1>("D1"); s<D2>("D2"); s<Inh>("Inh"); s<Out>("Out"); s<O2>("O2"); s<V>("V"); s<K>("K"); s<U>("U"); printf("\n");
  P<Thr> *a = 0; P<Mv> *b = 0; Bad *bp = 0; Usr *up = 0; printf("%d%d%d%d%d%d\n", noexcept(*a == *a), noexcept(*b == *b), noexcept(*a != *a), noexcept(bp->~Bad()), noexcept(up->~Usr()), noexcept(Q<Thr>{})); }
