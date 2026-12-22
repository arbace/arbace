// std: gnu++20 (clang only: g++ refuses designators out of the members' order)
// text: {:designator 1}
struct X { int x; int y; };
X m = {.y = 1, .x = 2};
int main() { return m.x == 2 && m.y == 1 ? 0 : 1; }
