// std: gnu++20
// queue 872: a designator of a name outside ASCII
// text: {:member 1}
struct P { int x = 0, é = 0; };
int main() { P p = {.é = 1}; return p.é - 1; }
