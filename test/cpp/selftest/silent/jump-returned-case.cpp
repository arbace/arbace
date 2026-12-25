// cpp-goto-1224: the same at a case label and a default (ab0c's reading), g++ 15.2's output
extern "C" int printf(const char *, ...); struct A { int k; ~A() { printf("~%d ", k); } }; struct T { ~T() { printf("t "); } };
A f(int c) { switch (c) { A a; case 0: a.k = 10; return a; case 1: a.k = 11; { T t; } return a; default: a.k = 12; if (c == 3) return a; break; } __builtin_unreachable(); }
void dirty() { volatile char b[4000]; for (int i = 0; i < 4000; i++) b[i] = (char)255; }
int main() { for (int i = 0; i < 4; i += i + 1) { dirty(); { A r = f(i); printf("[%d] ", r.k); } } printf("\n"); }
