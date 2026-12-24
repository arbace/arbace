// cpp-requires-ptr-1224: null pointer constants beside pointers and member pointers in a requirement, a non-author's cases; each
// answer g++ 15.2's and clang 23's in -std=gnu++20 and -std=c++20 -pedantic-errors alike (the queue's c77bbdd5e7)
// judged: all
struct Base { int k; void f(); };
template <class T> concept EqFalse = requires (T p) { p == false; };
template <class T> concept CndZero = requires (bool b, T p) { b ? 0 : p; };
template <class T> concept CndZeroR = requires (bool b, T p) { b ? p : 0; };
template <class T> concept CndNull = requires (bool b, T p) { b ? nullptr : p; };
template <class T> concept CndNullR = requires (bool b, T p) { b ? p : nullptr; };
static_assert(!EqFalse<int*>);             // false is no null pointer constant since C++11 (CWG 903)
static_assert(CndZero<int Base::*>);       // a literal 0 converts to a member pointer ([conv.mem]/1)
static_assert(CndZeroR<int Base::*>);
static_assert(CndZero<int*>);
static_assert(CndNull<int Base::*>);
static_assert(CndNull<void (Base::*)()>);
static_assert(CndNullR<int Base::*>);
static_assert(CndNull<int*>);
int main() { return 0; }
