// cpp-adl-off-1225: (f)(s) finds no function by its argument ([basic.lookup.argdep]/1); g++ 15.2 and clang++ 23 refuse it
namespace N { struct S {}; int f(S); }
int f(int); int main() { N::S s; return (f)(s); }
