// [except.handle]/14-15 (a constructor's function-try-block handler rethrows when it falls off its end; the members are already
// destroyed), [except.pre]/4 and [except.handle]/16 (an ordinary function's function-try-block may return). Standard output: "ok", exit 0.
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
struct M { int v; M(int x) : v(x) { if (x) throw x; } };
struct T { T() { L('t'); } ~T() { L('~'); } };
struct S {
  T t;
  M m;
  S(int x) try : t(), m(x) { L('b'); } catch (int e) { L('h'); }
};
static int f() try { throw 1; } catch (int) { return 5; }
int main() {
  int got = 0;
  try { S s(7); } catch (int e) { L('o'); got = e; }
  CHECK(LOG("t~ho"));
  CHECK(got == 7);
  { S s(0); }
  CHECK(LOG("tb~"));
  CHECK(f() == 5);
  return done();
}
