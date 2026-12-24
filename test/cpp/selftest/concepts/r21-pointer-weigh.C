// review of cpp-requires-ptr-1224: the cases the review weighs, each by the standard (C++20); `// ?` where the reviewer asks g++
// judged: all
struct Base { int k; }; struct Derived : Base {}; struct Other { int k; };
template <class T, class U> concept Cnd2 = requires (bool b, T p, U q) { b ? p : q; };
template <class T, class U> concept Eq2 = requires (T p, U q) { p == q; };
template <class T, class U> concept Rel2 = requires (T p, U q) { p < q; };
template <class T, class U> concept Sub2 = requires (T p, U q) { p - q; };
template <class T, class U> concept Asg2 = requires (T p, U q) { p = q; };
template <class T> concept IncT = requires (T p) { ++p; };
template <class T> concept AsgT = requires (T p) { p = p; };
template <class T> concept AddT = requires (T p) { p + 1; };
template <class T> concept ArrOps = requires (T (&a)[2], T* p) { a + 1; a - a; a < a; *a; a[0]; a == p; p - a; };
template <class T, class U> concept ArrSub = requires (T (&a)[2], U* p) { p - a; };
template <class T> concept RefInc = requires (const T& r) { ++r; };
template <class T> concept RefAsg = requires (T& r) { r = r; };
struct M { const int k; M& operator=(const M&) { return *this; } };
using F = void(); using FN = void() noexcept;
// qualification: the composite pointer type, cv-combined ([expr.type]/4)
static_assert(Cnd2<int**, const int* const*>);
static_assert(Cnd2<int**, const int**>);
static_assert(!Cnd2<int**, long**>);
static_assert(Eq2<int**, const int**>);
static_assert(!Eq2<int**, long**>);
static_assert(Rel2<int*, const int*>);
static_assert(Sub2<const int*, int*>);
// nullptr_t against a pointer
static_assert(Cnd2<decltype(nullptr), int*>);
static_assert(Eq2<decltype(nullptr), int*>);
static_assert(Cnd2<decltype(nullptr), decltype(nullptr)>);
static_assert(!Sub2<decltype(nullptr), int*>);
// void* against an object pointer
static_assert(Cnd2<void*, Base*>);
static_assert(Asg2<void*, int*>);
static_assert(!Asg2<int*, void*>);
static_assert(!Sub2<void*, int*>);
static_assert(Rel2<const void*, int*>);
// pointers to members
static_assert(Cnd2<int Base::*, int Derived::*>);
static_assert(Eq2<int Base::*, int Derived::*>);
static_assert(!Cnd2<int Base::*, int Other::*>);
static_assert(!Eq2<int Base::*, int Other::*>);
static_assert(!IncT<int Base::*>);
static_assert(!AddT<int Base::*>);
static_assert(Asg2<int Derived::*, int Base::*>);
static_assert(!Asg2<int Base::*, int Derived::*>);
// pointers to functions, with and without noexcept (C++17's composite, [conv.fctptr])
static_assert(Cnd2<FN*, F*>);
static_assert(Eq2<FN*, F*>);
static_assert(Asg2<F*, FN*>);
static_assert(!Asg2<FN*, F*>);
static_assert(!Sub2<F*, F*>);
static_assert(!AddT<FN*>);
// arrays decay in a requirement
static_assert(ArrOps<int>);
static_assert(!ArrSub<int, long>);
static_assert(ArrSub<int, const int>);
// const objects through a parameter's own type and references
static_assert(!IncT<int* const>);
static_assert(!AsgT<int* const>);
static_assert(IncT<int*>);
static_assert(!RefInc<int*>);
static_assert(RefAsg<M>);
static_assert(!RefAsg<const int>);
int main() { return 0; }
