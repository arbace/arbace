// cpp-requires-ptr-1224: shapes whose answers g++ 15.2 and clang 23 gave alike in both modes (the queue's dce4387db4)
// judged: all
template <class T, class U> concept Rel2 = requires (T p, U q) { p < q; };
template <class T, class U> concept Cnd2 = requires (bool b, T p, U q) { b ? p : q; };
using F = void(); using FN = void() noexcept;
static_assert(!Rel2<decltype(nullptr), int*>);  // [expr.rel]: nullptr_t is no pointer
static_assert(Rel2<F*, F*>);  // relational of function pointers
static_assert(Rel2<FN*, F*>);  // and with noexcept
static_assert(!Cnd2<void*, F*>);                   // void* and a function pointer: no composite pointer type
static_assert(!Rel2<int, int*>);                   // integer against a pointer
int main() { return 0; }
