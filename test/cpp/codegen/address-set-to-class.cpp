// An overload set given to a class parameter: the converting constructor's parameter type chooses its function ([over.ics.user]
// with [over.over]/1), a non-template's and a template's specialization, by name and by address; each picked function called.
extern "C" int printf(const char *, ...);
int h(int a) { return a + 2; }
int h(long a) { return a + 30; }
template <class T> int k(T a) { return (int)sizeof(T) * 100 + a; }
int k(char) { return 7; }
struct H { int (*p)(int); H(int (*q)(int)) : p(q) {} };
struct G { int (*p)(long); G(int (*q)(long)) : p(q) {} };
int call(H x) { return x.p(4); }
int callg(G x) { return x.p(5); }
int main() {
  printf("%d %d %d %d\n", call(h), call(&h), callg(h), callg(&h));
  printf("%d %d %d\n", call(k), call(&k), callg(k));
  return 0;
}
