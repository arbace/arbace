// std: gnu++20
// queue 872: a kept declaration as a condition
// text: {:designator 2}
struct P { int x, y; explicit operator bool() const { return x; } };
int main() { while (P p{.x{0}, .y{0}}) {} if (P p{.x{0}, .y{0}}) return 1; else return p.y; }
