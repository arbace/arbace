// cpp-checker-cond-1224 (review, main's table): operator int beside operator double, the integral operators' operand by the integral
// conversion alone, as g++ 15.2 takes them (clang++ 23 refuses ~c, c % 3 and c << 1 as ambiguous; g++ is this crop's reference)
struct C { operator int() { return 5; } operator double() { return 2.5; } };
int main() { C c; int r = ~c + c % 3 + (c << 1); switch (c) { case 5: r += 1; break; default: break; } return r; }
