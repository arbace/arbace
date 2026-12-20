// std: gnu++17
// text: 4
template <typename T> struct Const { static constexpr const bool value = false; };
template <typename T> struct Const<const T &> { static constexpr const bool value = true; };
struct S {
    const union { int a; float b; };
    volatile struct { int c; };
    S() : a(1) { c = 2; }
};
static union { int z; };
int main() {
    S s;
    z = 4;
    const union { int l = 6; };
    static_assert(Const<decltype((s.a))>::value, "const");
    static_assert(Const<decltype((l))>::value, "const");
    return s.a == 1 && s.c == 2 && z == 4 && l == 6 ? 0 : 1;
}
