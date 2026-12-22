// std: gnu++20
// queue 872: a kept declaration in an init part: one ;
// text: {:designator 3}
struct P { int x, y; };
int main() { for (P p{.x{0}, .y{0}}; p.x < 1; p.x++) {} if (P p{.x{0}, .y{0}}; p.x) return 1; switch (P p{.x{0}, .y{0}}; p.x) { default: return p.y; } }
