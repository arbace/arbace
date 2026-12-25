// [except.handle]/3-5 (the first matching handler in order; catch (...) last), [except.throw]/3 (a handler's reference names the
// exception object itself: a change survives `throw;`), a thrown pointer caught by pointer to base, a string literal by const
// char*. Standard output: "ok", exit 0.
extern "C" int printf(const char*, ...);
static int fails;
static void check(bool c, int line) { if (!c) { printf("FAIL line %d\n", line); ++fails; } }
#define CHECK(c) check((c), __LINE__)
static char lg[128];
static int ln;
static void L(char c) { lg[ln++] = c; lg[ln] = 0; }
static bool LOG(const char* s) {
  int i = 0;
  for (; s[i] && lg[i]; ++i) if (s[i] != lg[i]) break;
  bool r = s[i] == lg[i];
  if (!r) printf("log %s want %s\n", lg, s);
  ln = 0; lg[0] = 0;
  return r;
}
static int done() { printf(fails ? "BAD\n" : "ok\n"); return fails; }
struct B { int v = 1; virtual ~B() {} };
struct D : B { D() { v = 2; } };
static int f(int k) {
  try {
    if (k == 1) throw 1;
    if (k == 2) throw 2.5;
    if (k == 3) throw 'c';
    return 0;
  } catch (int i) { return 10 + i; } catch (double) { return 20; } catch (...) { return 30; }
}
int main() {
  CHECK(f(0) == 0);
  CHECK(f(1) == 11);
  CHECK(f(2) == 20);
  CHECK(f(3) == 30);
  int got = 0;
  try {
    try { throw 5; } catch (int& e) { e = 6; throw; }
  } catch (int e) { got = e; }
  CHECK(got == 6);
  static D d;
  try { throw &d; } catch (B* p) { got = p->v; }
  CHECK(got == 2);
  try { throw "x"; } catch (const char* s) { got = s[0]; }
  CHECK(got == 'x');
  try {
    try { throw 1; } catch (int) { try { throw 2; } catch (int j) { got = j; } throw; }
  } catch (int i) { got = got * 10 + i; }
  CHECK(got == 21);
  return done();
}
