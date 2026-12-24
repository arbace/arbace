// cpp-friends-1224 (the probe c1): a default argument's requirement naming an earlier parameter, `bool b = requires { t.p; }` after `T t`,
// p public, for a member template, a hidden friend template and two templates of namespace scope ([basic.scope.param], [dcl.fct.default]/9:
// an unevaluated operand may name it). Before, the code generator analyzed a call's default argument without the parameters in scope, the
// name unknown and the requirement false: `0 0 0 1`. The .out g++ 15.2's and clang++ 23's answer (main's queue f7b30d3528).
// expected: 1 1 1 1
extern "C" int printf(const char *, ...);
struct A {
  public: int p = 1;
  template <class T> static constexpr bool mem(T t, bool b = requires { t.p; }) { return b; }
  template <class T> friend constexpr bool fr(T t, bool b = requires { t.p; }) { return b; }
};
template <class T> constexpr bool st(T t, bool b = requires { t.p; }) { return b; }
template <class T> constexpr bool st2(T t, bool b = requires(T u) { u.p; }) { return b; }
constexpr int out[] = {A::mem(A{}), fr(A{}), st(A{}), st2(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
