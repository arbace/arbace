// cpp-words-1224: local classes of one name in overloads told apart by const and volatile alone are different classes, their static variables too
extern "C" int printf(const char *, ...);
struct S { int f() { struct Z { int g() { static int n = 0; return n += 1; } }; return Z().g(); } int f() volatile { struct Z { int g() { static int n = 100; return n += 1; } }; return Z().g(); } int f() const { struct Z { int g() { static int n = 1000; return n += 1; } }; return Z().g(); } };
int main() { S s; volatile S v; const S c{}; printf("%d ", s.f()); printf("%d ", v.f()); printf("%d ", c.f()); printf("%d\n", v.f()); }
