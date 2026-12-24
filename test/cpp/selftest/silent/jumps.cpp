// cpp-goto-1224: jumps that are right: past variables with no initialization, out of scopes and initializers, within one scope
extern "C" int printf(const char *, ...);
struct S { S() { printf("+"); } ~S() { printf("-"); } }; struct T { int a; }; struct Q { T t[2]; const int *p; };
template <class X> int past() { goto L; X s; L: return 3; }
int duff(int n) { int i = 0; switch (n % 4) { case 0: do { i++; case 3: i++; case 2: i++; case 1: i++; } while ((n -= 4) > 0); } return i; }
struct K { int v; K(int n) try : v(n) { goto L; L: v++; } catch (...) { } ~K() { goto L; L: printf("~%d\n", v); } };
int main(int argc, char **) {
  goto a; int x; T t; Q q[2]; static S once; extern int e; const char *s; enum { z = 3 };
a: x = z; t.a = 4; q[1].t[0].a = 5; printf("%d %d %d\n", x, t.a, q[1].t[0].a);
  goto b; { S gone; } b: printf("%d %d\n", past<T>(), duff(7));
  int y = ({ int r = 1; if (x == 3) goto c; r; }); printf("no %d\n", y);
c: switch (argc) { case 1: int w; w = 4; printf("%d\n", w); break; case 2: w = 5; break; default: S last; }
  int i = 0;
d: S again; if (++i < 3) goto d;
  { S o; { S p; goto f; } } f: printf("\n");
  try { goto g; g: throw 1; } catch (int v) { goto h; h: printf("%d\n", v); }
  auto l = [](int n) { if (n) goto L; return 1; L: return 2; }; printf("%d%d\n", l(0), l(1)); K k(3);
}
