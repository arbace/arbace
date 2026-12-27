// A friend named by `::`, the function the global namespace declared: it declares no second one in the class's namespace, which its arguments would find beside the first.
extern "C" int printf(const char *, ...);
namespace n { class E; }
extern "C" void *msg(void *);
int g(n::E *); int h(n::E &, int);
namespace n {
  int g(E *, int) { return 40; }
  class E { int v = 3; friend void * ::msg(void *); friend int (::g)(E *); friend int ::/* the global one */h(E &, int); friend int g(E *, int); };
  template <class T> struct B { friend int ::h(n::E &, int); friend int ::g(n::E *); };
}
extern "C" { void *msg(void *e) { return &((n::E *)e)->v; } const char *what(const n::E *e) { return *(int *)msg(const_cast<n::E *>(e)) == 3 ? "three" : "?"; } }
int g(n::E *e) { return e->v + 1; }
int h(n::E &e, int i) { return e.v * i; }
int main() { n::E e; n::B<int> b; (void)b; printf("%s %d %d %d\n", what(&e), g(&e), g(&e, 1), h(e, 5)); }
