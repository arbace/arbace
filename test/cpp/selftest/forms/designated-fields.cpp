// std: gnu++20
#define ONE 1
struct X { int x; int y; };
struct Y { int z; };
struct P { X a; int b = 3; X c[2]; const char *s; int (*f)(int, int); };
int ov(X v) { return 1; }
int ov(Y v) { return 2; }
P p = {.a = {.x = 1, .y = 2}, .b = 4, .c = {{1, 2}, {.y = 3}}, .s = "a, .b = 1", .f = [](int a, int b) { return a - b; }};
P q{.b = (1, 2), .s = nullptr};
X m = {.x = ONE, .y = (2)};
struct H {
    X v;
    H() : v{.x = 1, .y = 2} {}
    H(int a) : v({.x = a}) {}
};
X make() { return {.x = 5, .y = 6}; }
int main() {
    X *n = new X{.x = 1};
    X l = X{.y = 3};
    int r = n->x + l.y;
    delete n;
    l = {.x = 7, .y = 8};
    return p.a.y == 2 && p.c[1].y == 3 && p.f(3, 1) == 2 && q.b == 2 && m.y == 2 && H().v.y == 2 && H(9).v.x == 9 && make().y == 6 && r == 4 && l.y == 8 && ov({.z = 1}) == 2 ? 0 : 1;
}
