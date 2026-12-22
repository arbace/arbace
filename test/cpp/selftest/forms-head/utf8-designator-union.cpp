// std: gnu++20
// queue 872: a designator of a name outside ASCII, which picks the member
// text: {:member 1}
union U { int a; float é; };
int f(U u) { return u.é == 1.0f ? 0 : 1; }
int main() { return f({.é = 1.0f}); }
