// cpp-headers-7-1224, a58e's second reading (the third line of a58e's q1): an array prvalue of const elements, a braced functional
// cast of `using CI3 = const int[3]` and GNU's compound literal `(const int[3]){...}`, keeps its elements' const ([expr.type]/2
// adjusts no array), so it is not reference-compatible with int (&&)[3] ([dcl.init.ref]/4) and o(const int (&)[3]) is called:
// both compilers' output (main's runs, 2026-12-24). Before, o(int (&&)[3]), "4 4".
extern "C" int printf(const char *, ...);
using CI3 = const int[3];
int o(const int (&)[3]) { return 3; }
int o(int (&&)[3]) { return 4; }
int main() { int a = o(CI3{1, 2, 3}); int b = o((const int[3]){1, 2, 3}); printf("%d %d\n", a, b); }
