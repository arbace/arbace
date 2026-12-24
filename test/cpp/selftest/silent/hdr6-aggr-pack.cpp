// cpp-headers-6-1224: the overload set of lambdas for std::visit, class template argument deduction for an aggregate whose bases
// are a pack expansion (`struct ov : T...`), from two lambdas: the aggregate deduction candidate's trailing pack, P2082R1's
// [over.match.class.deduct]/1.5 and /1.8. Main's r01a (a58e's header census), <cstdio> left out; g++ 15.2's and clang++ 23's
// output, alike (main's run, 2026-12-24). Before: "no viable constructor or deduction guide for deduction of template arguments of 'ov'"
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class... T> struct ov:T...{using T::operator()...;};
int main(){ov o{[](int i){return i;},[](double){return 2;}};P("aggregate ctad of lambdas",o(5)+o(1.0));}
