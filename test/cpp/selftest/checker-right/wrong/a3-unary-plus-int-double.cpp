// cpp-checker-cond-1224 (review, main's table): +c of operator int beside operator double, ambiguous in g++ 15.2 and clang++ 23 alike
struct C { operator int() { return 5; } operator double() { return 2.5; } };
int main() { C c; return +c; }
// error: ambiguous call (a class operand of a built-in operator
