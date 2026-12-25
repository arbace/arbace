// cpp-static-init-1225: the class is incomplete in its own static member's initializer, [expr.sizeof]/1; it had printed 4
extern "C" int printf(const char *, ...); struct A { static constexpr int x = sizeof(A); int m; }; int main() { printf("%d\n", A::x); }
