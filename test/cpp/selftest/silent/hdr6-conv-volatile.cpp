// cpp-headers-6-1224: <atomic>'s read by its conversion, `operator int() const` beside `operator int() const volatile`: for an
// object that is not volatile the implicit object parameter `const A &` binds better than `const volatile A &`, [over.ics.rank]
// /3.2.6, and a volatile one's binds the volatile one alone, [over.match.funcs]/4 with [dcl.init.ref]/5. Main's r04a (a58e's
// header census), <cstdio> left out; g++ 15.2's and clang++ 23's output, alike (main's run, 2026-12-24). Before: "ambiguous call
// (the conversion of 'A' to {:k :b, :n :int} is ambiguous)"
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
struct A{operator int()const{return 3;}operator int()const volatile{return 4;}};
int main(){A a;volatile A b;int i=a;P("init",i);P("cast to its type",(int)a);P("cast to a wider",(long long)a);P("volatile",(long long)b);long l=a;P("implicit wider",l);}
