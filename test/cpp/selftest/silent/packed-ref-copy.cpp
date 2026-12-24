// cpp-packed-ref-1224: a class holding a packed field of a class not copied trivially, copied: g++ 15.2 refuses it in the class's
// implicit copy constructor ("cannot bind packed field '<anonymous>.B::n' to 'const NT&'", main's f-p7.cpp, here `packed,
// aligned(4)`, which the code generator lays out); the code generator, which had copied the field twice in silence (`9 8`,
// clang++ 23 `8 5`), refuses it by name where the member is wanted
extern "C" int printf(const char *, ...); extern "C" int puts(const char *);
struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x + 1) {} ~NT() {} };
struct B { char c; [[gnu::packed, gnu::aligned(4)]] NT n; B(int i) : c(1), n(i) {} };
int main() { B b(7); B b2 = b; printf("%d %d\n", b2.n.x, (int)sizeof(B)); }
