// cpp-lookup-late-2-1225 (acd00's reading): a cast to S (*)[N] is type-dependent, with no < in the call's text: the call does see the later function
extern "C" int printf(const char *, ...);
namespace ns { struct S { int i; }; }
int h(...) { return 1; }
template <int N> int a() { return h((ns::S (*)[N])0); }
template <int N> int b() { return h((ns::S (*)[3])0) * 10 + N; }
namespace ns { template <int N> int h(S (*)[N]) { return 2; } }
int main() { printf("%d %d\n", a<3>(), b<4>()); }
