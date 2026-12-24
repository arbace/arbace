// cpp-abi-flex-1224: a class with a flexible array member is MEMORY, by byval and sret, as g++ and clang++ pass it, nested too; one
// with an array of size 0 is in registers. Both had been in registers. Prints f 1 2 3 4 5 6 7 8 and main 21 22 23 24
extern "C" int printf(const char *, ...);
struct T { int n; int d[]; }; struct S { double n; double d[]; }; struct N { T t; }; struct Z { int n; int d[0]; };
T gt(int i) { T t; t.n = i; return t; }
S gs(int i) { S s; s.n = i; return s; }
N gn(int i) { N n; n.t.n = i; return n; }
Z gz(int i) { Z z; z.n = i; return z; }
void f(int a, T t, double x, S s, int b, N n, Z z, long c) { printf("f %d %d %d %d %d %d %d %ld\n", a, t.n, (int)x, (int)s.n, b, n.t.n, z.n, c); }
int main() { f(1, gt(2), 3, gs(4), 5, gn(6), gz(7), 8); printf("main %d %d %d %d\n", gt(21).n, (int)gs(22).n, gn(23).t.n, gz(24).n); }
