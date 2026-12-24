// The address of an overload set holding a function template, chosen by the target type ([over.over]/1-2): the non-template when its type is the target's, else the specialization deduced
int o(int) { return 1; } template <class T> int o(T) { return 2; } template <class T> int s(T x) { return x; } int s(char) { return 9; } int d(int (*f)(int)) { return f(4); }
int main() { int (*z)(long) = &o; int (*y)(int) = &o; int (*p)(int) = s; int (*q)(int) = &s; return z(0) + y(0) + p(1) + q(1) + d(s) + d(&s); }
