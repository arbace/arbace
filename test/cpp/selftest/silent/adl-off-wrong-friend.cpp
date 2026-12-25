// cpp-adl-off-1225: (f)(s) finds no function by its argument ([basic.lookup.argdep]/1); g++ 15.2 and clang++ 23 refuse it
struct A { friend int f(A) { return 1; } };
int main() { A a; return (f)(a); }
