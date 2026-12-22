// std: gnu++20
// queue 872: designated initializers with side effects
struct P { int a, b; };
int n = 0;
int main() { P p = {.a = n++, .b = n++}; return p.b - 1; }
