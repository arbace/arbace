// cpp-headers-7-1224: a requires-clause's binary fold in the function's name, Itanium's fR of the pack on the left and fL on
// the right (the codegen sample lambda-constraint's p3), after the parameters and in the template head: clang++ 23's names
// (NAME.names; g++ 15.2 spells a function parameter there fL0p_, its older form) and both compilers' output (main's runs,
// 2026-12-24). Before, the clause was left out of the name, _Z2p3IJiiEEiiDpRKT_.
extern "C" int printf(const char *, ...);
template <class... T> int p3(int k, const T &...x) requires requires { (x + ... + k); } { return 1; } int p3(...) { return 2; }
template <class... T> int q2(int k, const T &...x) requires requires { (k + ... + x); } { return 1; } int q2(...) { return 2; }
template <int... N> requires((N + ... + 0) > 3) int q4() { return 1; }
template <int... N> requires((0 + ... + N) > 3) int q5() { return 1; }
int main() { printf("%d%d %d%d %d%d\n", p3(1, 2, 3), p3(1, nullptr), q2(1, 2, 3), q2(1, nullptr), q4<1, 2, 3>(), q5<4>()); }
