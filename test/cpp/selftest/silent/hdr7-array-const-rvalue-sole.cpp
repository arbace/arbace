// cpp-headers-7-1224, a58e's second reading: an array prvalue of const elements, `CI3{1, 2, 3}`, binds no int (&&)[3]
// ([dcl.init.ref]/4 and /5.3), so the sole o(int (&&)[3]) is no viable function and the program is refused (the standard's
// reading; the compilers not yet run on this program). Before, the const elements were bound and it printed 4.
extern "C" int printf(const char *, ...);
using CI3 = const int[3];
int o(int (&&)[3]) { return 4; }
int main() { printf("%d\n", o(CI3{1, 2, 3})); }
