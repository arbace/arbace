// cpp-packed-ref-1224: a packed field of a class not copied trivially copied into a local, `NT x = a.n;`: g++ 15.2 refuses it
// ("cannot bind packed field 'a.A::n' to 'const NT&'", main's f-p4.cpp, here `packed, aligned(4)`); the code generator, which had
// copied it twice in silence (`9`, clang++ 23 `8`), refuses it by name
extern "C" int printf(const char *, ...); extern "C" int puts(const char *);
struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x + 1) {} ~NT() {} };
struct A { char c; [[gnu::packed, gnu::aligned(4)]] NT n; A(int i) : c(1), n(i) {} };
int main() { A a(7); NT x = a.n; printf("%d\n", x.x); }
