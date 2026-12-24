// cpp-loud-1224: a reference bound to a temporary with a destructor and a constant value: the value is there before the program starts, as in g++'s
// (clang++ 23 fills it at the start, and faults here), the destructor registered where the variable stands
extern "C" int printf(const char *, ...);
struct Dt { int v; ~Dt() { printf("~%d ", v); } }; struct Db : Dt { int k = 7; ~Db() { printf("~Db%d ", k); } }; struct Ck { int n; Ck(int n) : n(n) {} ~Ck() { printf("~Ck%d ", n); } };
int early(); int e0 = early(); Ck a(1); extern const Dt &rd; int e = rd.v; const Dt &rd = Dt{5}; Ck b(2); extern const Dt &rb; int g = rb.v; const Dt &rb = Db{{8}}; Ck c(3); extern Dt (&&ar)[2]; int f = ar[1].v; Dt (&&ar)[2] = {{10}, {11}}; inline const Dt &il = Dt{12}; template <class T> struct W { static const T &w; }; template <class T> const T &W<T>::w = T{13}; const Dt &l() { static const Dt &s = Dt{14}; return s; }
int early() { return il.v + W<Dt>::w.v; }
int main() { printf("%d ", e0); printf("%d %d %d %d %d %d\n", e, g, f, il.v, W<Dt>::w.v, l().v); }
