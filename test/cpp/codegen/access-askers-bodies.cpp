extern "C" int printf(const char *, ...);
// a friend function template's body, made for an initializer, a variable template, a concept or a requires-clause: it is the friend that asks
template <int N> class F { int p; public: constexpr F() : p(1) {} template <class T> friend constexpr int is(T); static constexpr int in() { return requires(F f) { f.p; }; } };
template <class T> constexpr int is(T t) { if constexpr (requires { t.p; }) return 5; else return 6; }
template <class T> constexpr int no(T t) { if constexpr (requires { t.p; }) return 7; else return 8; }
template <class T> constexpr int vt = is(T());
template <class T> concept c = is(T()) == 5;
template <class T> requires (is(T()) == 5) int rq(T) { return 1; }
int rq(...) { return 2; }
int k = is(F<0>());
constexpr int kc = is(F<1>());
int n = no(F<5>());
int in = F<6>::in();
int main() {
  printf("%d %d %d %d %d %d %d %d\n", k, is(F<0>()), kc, vt<F<2>>, c<F<3>>, rq(F<4>()), n, in);
}
