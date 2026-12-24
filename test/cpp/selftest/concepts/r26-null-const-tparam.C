// cpp-null-const-1224: a template parameter's zero is no null pointer constant since C++11 ([conv.ptr]/1, CWG 903: an integer
// literal alone), in the checker as in the code generator: t<0>()'s f(M) takes f(...), and of bool, char, an enumeration, long
// alike; a constant variable's requirement unsatisfied. Line 12, u<0>'s pointer initialized from M: clang++ 23 refuses it
// ("cannot initialize a variable of type 'int *' with an rvalue of type 'int'"), g++ 15.2 takes it (the queue's be1b6020cf);
// the standard's and clang's answer is ours, its mark here ours alone
// judged: all
enum E { E0 = 0 };
constexpr int f(int *) { return 1; }
constexpr int f(...) { return 2; }
template <int M> constexpr int t() { return f(M); }
static_assert(t<0>() == 2);
template <int M> void u() { int *q = M; (void)q; }  // { dg-error "cannot convert|cannot initialize" }
template void u<0>();
template <bool B> constexpr int tb() { return f(B); }
template <char C> constexpr int tc() { return f(C); }
template <E V> constexpr int te() { return f(V); }
template <long L> constexpr int tl() { return f(L); }
static_assert(tb<false>() == 2 && tc<'\0'>() == 2 && te<E0>() == 2 && tl<0>() == 2);
static_assert(f(0) == 1);
constexpr int N = 0;
static_assert(f(N) == 2);
template <class T> constexpr bool C = requires(T p) { p == N; };
static_assert(!C<int *>);
int main() { return 0; }
