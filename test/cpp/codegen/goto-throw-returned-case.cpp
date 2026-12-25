// cpp-goto-1224: (clang++ refuses the jump: .out is g++ 15.2's) the same at a case label and a default (ab0c's reading), g++ 15.2's output
extern "C" int printf(const char *, ...); struct A { int k; ~A() { printf("~%d ", k); } }; struct T { ~T() { printf("t "); } };
A f(int c) { switch (c) { A a; case 0: a.k = 10; return a; case 1: a.k = 11; if (c == 1) { T t; throw 1; } return a; default: a.k = 12; if (c == 3) return a; break; } throw 2; }
void dirty() { volatile char b[4000]; for (int i = 0; i < 4000; i++) b[i] = (char)255; }
int main() { for (int i = 0; i < 4; i++) { dirty(); try { A r = f(i); printf("[%d] ", r.k); } catch (int x) { printf("c%d ", x); } } printf("\n"); }
