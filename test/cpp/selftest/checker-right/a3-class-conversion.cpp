// cpp-checker-cond-1224 (review, main's table): operator int beside a conversion to a class, which is no built-in operator's operand:
// ~c, c + 1, !c, -c by the int (g++ 15.2 and clang++ 23); and operator int beside operator bool, !c
struct S { int v; }; struct C { operator int() { return 5; } operator S() { return S{1}; } };
struct B { operator int() { return 0; } operator bool() { return true; } };
int main() { C c; B b; return ~c + (c + 1) + !c + -c + !b; }
