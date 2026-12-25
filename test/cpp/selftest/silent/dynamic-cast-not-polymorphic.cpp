// cpp-static-assert-1224: a downcast from a class without a virtual function
extern "C" int printf(const char *, ...); struct Inc { int i; }; struct Ar { int a; int b; }; struct Two : Inc {}; struct Dyn { virtual ~Dyn() {} int d = 7; void f() { printf("%d\n", d); } }; struct DD : Dyn {}; struct Un;
int main() { Inc i{3}; Two *t = dynamic_cast<Two *>(&i); printf("%d\n", t == nullptr); }
