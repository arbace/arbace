// cpp-goto-1224: (clang++ refuses the jump: .out is g++ 15.2's) past the object a function returns, whose flag the declaration passed would have made false
extern "C" int printf(const char *, ...); inline void p(int x) { printf("%d ", x); }
struct A { int k; ~A() { p(k); } }; struct B { int k; }; int n;
A f(bool c) { if (c) goto L; { A z{9}; } { p(0); } A a; L: a.k = 5; if (n) throw 1; if (n == 0 && a.k == 6) goto M; return a; M: a.k++; goto L; } void g(bool c) { if (c) goto L; B b[2]; L: b[1].k = 7; p(b[1].k); } int main() { { A r = f(false); p(1); } { A r = f(true); p(2); } n = 1; try { f(true); } catch (int) { p(3); } g(false); g(true); }
