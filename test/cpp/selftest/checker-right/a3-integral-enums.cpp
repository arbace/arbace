// cpp-checker-cond-1224 (a32a's z10, z08, z35): c | 1 of operator E (an enumeration with a scope) beside operator int is the int's
// (both compilers); of an unscoped enumeration's beside operator int, and x >>= c, x |= c of int beside double, g++ 15.2's choice
// (clang++ 23 refuses those as ambiguous; g++ is this crop's reference)
enum class E { a = 1 }; enum U { u = 1 };
struct C { operator E() { return E::a; } operator int() { return 4; } };
struct K { operator U() { return u; } operator int() { return 4; } };
struct D { operator int() { return 1; } operator double() { return 2.5; } };
int main() { C c; K k; D d; int x = 8; x >>= d; x |= d; return (c | 1) + (k | 1) + x; }
