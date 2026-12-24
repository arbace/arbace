// cpp-checker-cond-1224 (review, main's table): operator int beside operator int *, ~c and c % 3 by the int (g++ 15.2 and clang++ 23)
int g; struct C { operator int() { return 5; } operator int *() { return &g; } };
int main() { C c; return ~c + c % 3; }
