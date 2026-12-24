// cpp-headers-6-1224: the bound and the element type of `T (&&)[N]` and `const T (&)[N]` deduced from a braced list,
// [temp.deduct.call]/1 (P'[N]: P' from each element, N from the list's length), as std::to_array({3, 1, 2}) asks. Main's r02a
// (a58e's header census), <cstdio> and <cstddef> left out; g++ 15.2's and clang++ 23's output, alike (main's run, 2026-12-24).
// Before: "no viable function among 0 for 1 arguments"
extern "C" int printf(const char *, ...);
typedef decltype(sizeof 0) size_t;
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class T,size_t N> int f(T(&&)[N]){return N;} template<class T,size_t N> int g(const T(&)[N]){return N;}
int main(){P("f({..})",f({3,1,2}));P("g({..})",g({3,1}));P("f of a string temp",g("abc"));}
