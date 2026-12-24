// cpp-inherit-virtual-1224: a variadic constructor inherited through a virtual base, which clang's CodeGen does not compile: refused by name
extern "C" int printf(const char *, ...);
struct B2 { int v; B2(const char *f, ...) : v(7) { printf("B2(%s) ", f); } };
struct V2 : virtual B2 { using B2::B2; };
int main() { V2 a("x", 1); printf("| %d\n", a.v); }
