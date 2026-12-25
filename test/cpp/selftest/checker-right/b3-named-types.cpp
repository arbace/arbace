typedef int F(int); F a1; int a1(int); using P = int (*)(int); P a2; template <class T> using id = T; id<int(int)> a3; int a3(int); template <class T> struct rp { typedef T type; }; rp<int(int)>::type a4; int a4(int);
struct S { typedef int F(int); }; S::F a5; int a5(int); int a6(int); typedef decltype(a6) A; A a7; int a7(int); namespace N { typedef int F(int); } N::F a8; int a8(int);
int main() { }
