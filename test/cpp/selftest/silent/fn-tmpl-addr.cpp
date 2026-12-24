// cpp-decltype-function-1224: the address of a function template's specialization, named by a template-id or deduced from the
// target type ([temp.arg.explicit]/4, [over.over]/2, [temp.deduct.funcaddr]): `&g<false>`, `&h<int>` and `&h` had been refused
// "codegen: lvalue", `auto t = &h<long>;` "call of a non-function"
#include <stdio.h>
template<bool B> int g(int x) noexcept(B) { return B ? x : -x; }
template<class T> int h(T x) { return (int)x + 1; }
int call(int (*f)(int), int x) { return f(x); }
int main() {
  int (*p)(int) = &g<false>;
  int (*q)(int) noexcept = &g<true>;
  int (*r)(int) = &h<int>;
  int (*s)(int) = &h;
  auto t = &h<long>;
  int (*u)(int);
  u = &h<int>;
  printf("%d %d %d %d %d %d %d %d\n", p(1), q(1), r(1), s(2), t(3L), u(4), call(&h<int>, 5), call(&h, 6));
  printf("%d %d\n", (int)(p == &g<false>), (int)(r == s));
  return 0;
}
