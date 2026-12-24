// cpp-checker-cond-1224 (review, a32a's q6-xvalues-base): two xvalues of a derived and a base class
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; struct D : B { }; int main() { D d{{3}}; B a{4}; B &&r = b ? static_cast<D &&>(d) : static_cast<B &&>(a); return r.v; }
