// cpp-decltype-function-1224: a declarator whose type is a function type by another road than its own declarator -- decltype
// of a function, a typedef or an alias of that, an alias template -- declares a function ([dcl.fct]/16, [dcl.type.decltype]/1.3,
// [temp.alias]/2), not a variable: before, `decltype(pf) u1;` had been a variable of one byte, called as a function; and its
// noexcept the type's ([except.spec]/1), `decltype(nf) u2;` and `A u4;` had been potentially-throwing (`FN u9;` a control)
#include <stdio.h>
template<class T> struct rp { typedef T type; };
template<class T> struct rp<T*> { typedef T type; };
template<class T> using rp_t = typename rp<T>::type;
template<class T> using id = T;
template<class A, class B> struct same { static const bool value = false; };
template<class A> struct same<A, A> { static const bool value = true; };
int nf(int x) noexcept { return x; }
int pf(int x) { return x; }
typedef int FN(int) noexcept;
decltype(pf) u1;
decltype(nf) u2;
typedef decltype(pf) D;
D u3;
using A = decltype(nf);
A u4;
rp_t<decltype(&pf)> u5;
id<int(int)> u6;
namespace N { decltype(pf) u7; }
rp<int(int)>::type u8;
FN u9;
int u1(int x) { return x + 1; }
int u2(int x) noexcept { return x + 2; }
int u3(int x) { return x + 3; }
int u4(int x) noexcept { return x + 4; }
int u5(int x) { return x + 5; }
int u6(int x) { return x + 6; }
int N::u7(int x) { return x + 7; }
int u8(int x) { return x + 8; }
int u9(int x) noexcept { return x + 9; }
int main() {
  printf("%d %d %d %d %d %d %d %d\n", u1(0), u2(0), u3(0), u4(0), u5(0), u6(0), N::u7(0), u8(0));
  printf("%d %d %d %d %d %d\n", (int)noexcept(u2(0)), (int)noexcept(u1(0)), (int)noexcept(u4(0)), (int)same<decltype(u3), int(int)>::value, (int)noexcept(u9(0)), u9(0));
  int (*p)(int) = u5;
  printf("%d %d\n", p(10), (int)sizeof(&u1));
  return 0;
}
