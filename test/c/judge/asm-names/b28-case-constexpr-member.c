struct S { int a; };
constexpr struct S s = { 4 };
int f (int x) { switch (x) { case s.a: return 1; } return 0; }
