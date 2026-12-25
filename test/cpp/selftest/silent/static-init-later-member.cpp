// cpp-static-init-1225: a member declared later is not found in a static member's initializer, [basic.scope.class]; it had printed 2
extern "C" int printf(const char *, ...); struct A { static constexpr int x = y; static constexpr int y = 2; }; int main() { printf("%d\n", A::x); }
