struct S { int a; struct { int x, y; } in; };
constexpr struct S s = { 4, { 5, 6 } };
int f (int x) { switch (x) { case s.a: return 10; case s.in.y: return 20; } return 0; }
int main (void) { return f (4) + f (6) + f (5); }
