// A requirement in a default argument is judged where the function is declared ([class.access]/8: the names in a default argument
// are checked at its declaration, as the function's own): the class's member and its friend have the access, a stranger not.
// expected: 1 1 0
extern "C" int printf(const char *, ...);
struct A {
  private: int p = 1;
  public: template <class T> static constexpr bool mem(T t, bool b = requires { t.p; }) { return b; }
  template <class T> friend constexpr bool fr(T t, bool b = requires { t.p; }) { return b; }
};
template <class T> constexpr bool st(T t, bool b = requires { t.p; }) { return b; }
constexpr int out[] = {A::mem(A{}), fr(A{}), st(A{})};
int main() { for (int v : out) printf("%d ", v); printf("\n"); return 0; }
