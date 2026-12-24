// cpp-headers-7-1224: a requires-clause's sizeof... of a pack in the function's name, Itanium's sZ of a function parameter
// (the codegen sample lambda-constraint's p1) and of a template parameter, after the parameters and in the template head:
// clang++ 23's names (NAME.names; g++ 15.2 spells a function parameter there fL0p_, its older form) and both compilers'
// output (main's runs, 2026-12-24). Before, the clause was left out of the name, _Z2p1IJiiEEiDpT_.
extern "C" int printf(const char *, ...);
template <class... T> int p1(T... x) requires(sizeof...(x) > 1) { return 1; } int p1(...) { return 2; }
template <class... T> int q1(T... x) requires(sizeof...(T) > 1) { return 1; } int q1(...) { return 2; }
template <class... T> requires(sizeof...(T) > 1) int q3(T... x) { return 1; } int q3(...) { return 2; }
int main() { printf("%d%d %d%d %d%d\n", p1(1, 2), p1(1), q1(1, 2), q1(1), q3(1, 2), q3(1)); }
