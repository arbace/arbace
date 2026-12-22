// std: gnu++20
// queue 872: a definition outside its class whose name a macro writes keeps its class
#define NM(n) n
#define NAME f2
#define CAT(a, b) a##b
struct S { static int v; int f1(); int f2(); int f3(); };
int S::NM(v) = 0;
int S::NM(f1)() { return 0; }
int S::NAME() { return 0; }
int S::CAT(f, 3)() { return 0; }
int main() { S s; return S::v + s.f1() + s.f2() + s.f3(); }
