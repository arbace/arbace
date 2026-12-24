// cpp-headers-7-1224: a 12-byte class's generic atomic exchange stays libatomic's generic __atomic_exchange (its size the first
// argument) under g++ 15.2, which the link has not: refused by that name.
extern "C" int printf(const char *, ...);
struct T { int a, b, c; };
int main() { T t{1, 2, 3}, u{4, 5, 6}, o; __atomic_exchange(&t, &u, &o, 5); printf("%d\n", o.a + t.a); }
