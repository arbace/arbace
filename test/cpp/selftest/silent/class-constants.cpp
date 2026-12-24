// Constants of class type (cpp-narrow-targs-1224), [expr.const]/9 and /12: an enumerator's initializer and a new-expression's bound by the class's
// conversion function, the enumerator's to its fixed type. The output is g++ 15.2's and clang++ 23's.
extern "C" int printf(const char *, ...);
struct CI { constexpr operator int() const { return 3; } }; struct CB { constexpr operator bool() const { return true; } }; struct CE { constexpr explicit operator bool() const { return true; } constexpr operator int() const { return 9; } };
enum A : bool { h = CB{} }; enum B { i = CI{}, j }; enum C : unsigned char { k = CI{}, l = CB() }; enum class D { m = CI(), n = CE() }; enum F : bool { o = CB() }; int main() { int *p = new int[CI{}]{1, 2, 3}; printf("%d %d %d %d %d %d %d %d %d\n", h, i, j, k, l, (int)D::m, (int)D::n, o, p[2]); }
