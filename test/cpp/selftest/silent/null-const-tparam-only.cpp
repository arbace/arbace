// cpp-null-const-1224: a template parameter's zero of an integer type converts to a pointer where nothing better is viable: an
// initialization, a return, an assignment, a call of g(int *) alone, a mem-initializer, a default member initializer, a default
// argument; beside f(...) the ellipsis wins (the last, 2). The output is g++ 15.2's; clang++ 23 refuses the seven (the queue's c25d89857b)
extern "C" int printf(const char *, ...);
int g(int *p) { return p ? 1 : 0; }
int f(int *) { return 1; }
int f(...) { return 2; }
template <int M> int *init() { int *q = M; return q; }
template <int M> int *ret() { return M; }
template <int M> int *asg() { int x = 1; int *p = &x; p = M; return p; }
template <int M> int call() { return g(M); }
template <int M> struct A { int *p; A() : p(M) {} };
template <int M> struct B { int *p = M; };
template <int M> int dflt(int *p = M) { return p ? 1 : 0; }
template <int M> int ovl() { return f(M); }
int main() {
  printf("%d %d %d %d %d %d %d %d\n", init<0>() == nullptr, ret<0>() == nullptr, asg<0>() == nullptr, call<0>(),
              A<0>().p == nullptr, B<0>().p == nullptr, dflt<0>(), ovl<0>());
}
