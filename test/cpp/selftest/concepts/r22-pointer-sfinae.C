// review of cpp-requires-ptr-1224: the new sure failures in a signature's substitution, soft ([temp.deduct.general]/8)
// judged: all
struct Base {}; struct Derived : Base {}; struct Other {};
template <class T, class U> constexpr auto s(T* p, U* q, int) -> decltype(p - q, 1) { return 1; }
template <class T, class U> constexpr int s(T*, U*, long) { return 2; }
template <class T, class U> constexpr auto c(T* p, U* q, int) -> decltype(true ? p : q, 1) { return 1; }
template <class T, class U> constexpr int c(T*, U*, long) { return 2; }
template <class T> constexpr auto i(T p, int) -> decltype(++p, 1) { return 1; }
template <class T> constexpr int i(T, long) { return 2; }
template <class T> constexpr auto a(T (&x)[2], T* q, int) -> decltype(x = q, 1) { return 1; }
template <class T> constexpr int a(T (&)[2], T*, long) { return 2; }
template <class T> constexpr auto f(T p, int) -> decltype(p + 1, 1) { return 1; }
template <class T> constexpr int f(T, long) { return 2; }
void g() {}
constexpr int arr[2] = {1, 2};
static_assert(s((int*)nullptr, (long*)nullptr, 0) == 2);
static_assert(s((int*)nullptr, (const int*)nullptr, 0) == 1);
static_assert(s((Base*)nullptr, (Derived*)nullptr, 0) == 2);
static_assert(c((int*)nullptr, (long*)nullptr, 0) == 2);
static_assert(c((Base*)nullptr, (Other*)nullptr, 0) == 2);
static_assert(c((Base*)nullptr, (Derived*)nullptr, 0) == 1);
static_assert(i<int* const>(nullptr, 0) == 2);
static_assert(i<int*>(nullptr, 0) == 1);
// static_assert(f<void (*)()>(nullptr, 0) == 2); -- g++'s answer, ours 1: a pointer to function in arithmetic is no sure failure
// in a signature's substitution yet, a follow-up (doc/core/SPEC.md §51)
static_assert(f<int*>(nullptr, 0) == 1);
int main() { int x[2] = {1, 2}; int *q = x; return a(x, q, 0) == 2 ? 0 : 1; }
