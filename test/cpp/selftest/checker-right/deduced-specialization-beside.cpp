// An explicit specialization whose arguments are deduced, beside an ordinary function of the same type: two functions, [temp.expl.spec]/1
struct S { int p(int) { return 9; } template <class T> int p(T) { return 10; } };
template <> int S::p(int) { return 24; }
template <class T> int g(T) { return 2; } int g(int);
template <> int g(int) { return 14; }
int g(int) { return 15; }
int main() { S s; return s.p(1) + s.p<>(1) + g(1) + g<>(1) - 62; }
