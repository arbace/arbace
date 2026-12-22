// std: gnu++17
// text: {:member 2}
// g++ and clang give an anonymous union's or struct's members their own types, its `const` or `volatile` aside (`decltype((s.a))` is
// `int &`), so no program's meaning shows these two lost: the tokens do. The `static` a union at namespace scope must have.
struct S {
    const union { int a; float b; };
    volatile struct { int c; };
    S() : a(1) { c = 2; }
};
static union { int z; };
int main() {
    S s;
    z = 4;
    return s.a == 1 && s.c == 2 && z == 4 ? 0 : 1;
}
