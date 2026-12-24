// cpp-requires-ptr-1224: built-in operators on pointers in a requires-expression ([over.built], [expr.ass], [expr.pre.incr],
// [expr.add], [expr.rel], [expr.eq], [expr.cond]/7, [expr.sub]), each concept's answer g++ 15.2's in -std=gnu++20 and in -std=c++20
// -pedantic-errors alike (.tmp/for-main/cpp-requires-ptr-1224/requires-ptr.cpp's run). Every static_assert must be judged.
// judged: all
struct Base {}; struct Derived : Base {}; struct Other {};
template <class T, class U> concept Asg = requires (T* p, U* q) { p = q; };
template <class T, class U> concept AsgC = requires (T* const p, U* q) { p = q; };
template <class T> concept ArrAsg = requires (T (&a)[2], T* q) { a = q; };
template <class T> concept WriteThru = requires (T* p) { *p = *p; };
template <class T> concept IncC = requires (T* const p) { ++p; };
template <class T> concept DecC = requires (T* const p) { p--; };
template <class T> concept Inc = requires (T* p) { ++p; };
template <class T> concept PostInc = requires (T* p) { p++; };
template <class T, class U> concept Sub = requires (T* p, U* q) { p - q; };
template <class T, class U> concept Rel = requires (T* p, U* q) { p < q; };
template <class T, class U> concept Eq = requires (T* p, U* q) { p == q; };
template <class T, class U> concept Cnd = requires (bool b, T* p, U* q) { b ? p : q; };
template <class T> concept Idx = requires (T* p) { p[1]; };
template <class T> concept AddK = requires (T* p) { p + 1; };
template <class T> concept AddP = requires (T* p, T* q) { p + q; };
using F = void();
static_assert(!Asg<int, long>);
static_assert(!Asg<int, const int>);
static_assert(Asg<const int, int>);
static_assert(!Asg<Derived, Base>);
static_assert(Asg<Base, Derived>);
static_assert(!AsgC<int, int>);
static_assert(!ArrAsg<int>);
static_assert(!WriteThru<const int>);
static_assert(WriteThru<int>);
static_assert(!IncC<int>);
static_assert(!DecC<int>);
static_assert(Inc<int>);
static_assert(!Inc<void>);
static_assert(!PostInc<void>);
static_assert(!Inc<F>);
static_assert(Sub<int, const int>);
static_assert(!Sub<int, long>);
static_assert(!Sub<Base, Derived>);
static_assert(!Sub<void, void>);
static_assert(!Sub<F, F>);
static_assert(Rel<Base, Derived>);
static_assert(!Rel<int, long>);
static_assert(Rel<void, int>);
static_assert(Eq<void, int>);
static_assert(!Eq<Base, Other>);
static_assert(!Eq<int, long>);
static_assert(Cnd<Base, Derived>);
static_assert(Cnd<const int, int>);
static_assert(!Cnd<int, long>);
static_assert(!Cnd<Base, Other>);
static_assert(Cnd<void, int>);
static_assert(Idx<int>);
static_assert(!Idx<void>);
static_assert(!Idx<F>);
static_assert(!AddK<void>);
static_assert(!AddK<F>);
static_assert(!AddP<int>);
int main() { return 0; }
