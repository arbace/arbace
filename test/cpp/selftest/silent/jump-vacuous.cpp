// cpp-goto-1224: past a class whose constructor alone is trivial, CWG 2256: destroyed at its scope's end though jumped past; g++ 15.2's output
extern "C" int printf(const char *, ...); struct S { S() { printf("+"); } ~S() { printf("-"); } }; struct D { int a; ~D() { printf("d%d ", a); } };
int f(int c) { S o; if (c == 0) goto L; { S i; if (c == 1) goto L; } D d; d.a = 0; if (c == 2) goto L; d.a = 5; L: d.a = c < 2 ? 8 : d.a; c = 2; d.a++; if (d.a < 9) goto L; printf("[%d]", c); return d.a; }
int main() { for (int i = 0; i < 4; i++) { printf("%d\n", f(i)); } goto M; D e; M: e.a = 1; switch (e.a) { case 0: D z; z.a = 3; break; case 1: z.a = 4; } printf("end "); }
