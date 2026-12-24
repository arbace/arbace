// cpp-null-const-1224: before C++11 a null pointer constant is any integral constant expression of value zero ([conv.ptr]/1
// of C++03): `1 - 1`, a constant variable read, a class's static constant through a template parameter; f(int *) beside f(...)
// takes each, as g++ 15.2 -std=c++98 does (the checker had refused `1 - 1` and taken f(...) for the others: a `two`, no `one`)
// std: c++98
struct one { char c; };
struct two { char c[2]; };
one f(int *);
two f(...);
static const int zero = 0;
struct T { static const int z = 0; };
template <class U> one by_member() { return f(U::z); }
int *p = 1 - 1;
one by_zero = f(zero);
one by_literal = f(0);
one m = by_member<T>();
void g() { int *q = 2 - 2; (void)q; }
