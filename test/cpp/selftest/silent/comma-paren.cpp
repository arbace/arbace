// cpp-dead-case-1224 (main's review of 765e58b391, b05, varied so that no exception runs): a comma expression in parentheses
// as a default member initializer and as an operand of &&. g++ 15.2 and clang++ 23 take main's b05; here p prints in place of
// out's throw. Prints 0, 131, 1, 133, 1, at 765e58b391 too: the parser's decline the review saw is not met here, nor in the checker
// (concepts-diag over b05 itself passes) nor by the code generator over b05 (generated); b05 itself stops at its throw (rt-stub.c).
extern "C" int printf(const char *, ...);
void p(int x) { printf("%d\n", x); }
bool g(int k) { return k && (p(131), true); } struct Z { int a = (p(133), 1); }; int j() { Z z; return z.a; }
int main() { p(g(0)); p(g(1)); p(j()); }
