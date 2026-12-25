// cpp-static-assert-1224: a member named through a class that is no base
extern "C" int printf(const char *, ...); struct Inc { int i; }; struct Ar { int a; int b; }; struct Two : Inc {}; struct Dyn { virtual ~Dyn() {} int d = 7; void f() { printf("%d\n", d); } }; struct DD : Dyn {}; struct Un;
int main() { Inc i{3}; printf("%d\n", i.Ar::b); }
