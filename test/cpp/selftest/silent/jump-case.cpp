// cpp-goto-1224: a case label past one, a template's specialization
struct S { S(); ~S(); }; template <class X> int f(int c) { switch (c) { case 0: X x; break; case 1: return 2; } return 1; } int main() { return f<int>(1) + f<S>(1); }
