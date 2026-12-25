// cpp-adl-off-1225: [basic.lookup.argdep]/1, /3, no argument-dependent lookup: in a signature and in a requirement
namespace N { struct S {}; int f(S); }
int f(int); template <class T> auto t(T s) -> decltype((f)(s)); template <class T> char t(...); static_assert(sizeof(t<N::S>(N::S())) == 1);
template <class T> concept C = requires(T s) { (f)(s); }; template <class T> concept D = requires(T s) { f(s); }; static_assert(!C<N::S> && D<N::S>); int main() {}
