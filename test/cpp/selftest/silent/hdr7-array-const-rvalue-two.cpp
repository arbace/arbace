// cpp-headers-7-1224, a58e's second reading, between two rvalue references: b, p(CI3{1, 2, 3}) of `using CI3 = const int[3]`,
// is 5, p(const int (&&)[3]), since the prvalue's const elements are not reference-compatible with int[3] ([dcl.init.ref]/4) and
// p(int (&&)[3]) has no conversion; before, 6, that one ranked better as the less qualified ([over.ics.rank]/3.2.6). Its controls:
// a, o(I3{1, 2, 3}), 4, the rvalue reference over the const lvalue one (/3.2.3); c, p(I3{1, 2, 3}), 6, the less qualified one.
// Both compilers print "4 5 6" (main's runs, 2026-12-24).
extern "C" int printf(const char *, ...);
using I3 = int[3];
using CI3 = const int[3];
int o(const int (&)[3]) { return 3; }
int o(int (&&)[3]) { return 4; }
int p(const int (&&)[3]) { return 5; }
int p(int (&&)[3]) { return 6; }
int main() { int a = o(I3{1, 2, 3}); int b = p(CI3{1, 2, 3}); int c = p(I3{1, 2, 3}); printf("%d %d %d\n", a, b, c); }
