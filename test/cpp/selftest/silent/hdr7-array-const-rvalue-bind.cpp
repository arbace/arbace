// cpp-headers-7-1224, a58e's second reading: `int (&&r)[3] = CI3{1, 2, 3};` of `using CI3 = const int[3]` binds nothing, the
// prvalue's const elements not reference-compatible with int[3] ([dcl.init.ref]/4 and /5.3), and an array is not initialized from
// an expression (/5.4): refused (the standard's reading; the compilers not yet run on this program). Before, the const elements
// were bound and it printed 3.
extern "C" int printf(const char *, ...);
using CI3 = const int[3];
int main() { int (&&r)[3] = CI3{1, 2, 3}; printf("%d\n", r[2]); }
