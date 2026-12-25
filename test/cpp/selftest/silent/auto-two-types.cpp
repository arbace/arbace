// cpp-part-address-1225: the declarators of one declaration deduce one type for its auto, [dcl.spec.auto.general]/9; `b` had been a double
template <class T> int f(T x) { auto a(1), b(2.5); return a; }
int main() { return f(1) - 1; }
