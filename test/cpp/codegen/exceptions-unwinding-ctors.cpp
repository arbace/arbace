// [except.ctor]/1-3 (unwinding destroys the automatic objects constructed since the try block, in reverse order), [except.ctor]/3
// and [class.base.init] (a constructor that throws: its fully constructed bases and members destroyed, in reverse), [dcl.init.aggr]
// and [except.ctor]/3 (an array: the constructed elements destroyed in reverse). Standard output: "ok", exit 0.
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
struct T { char c; T(char x) : c(x) { L(c); } ~T() { L(c - 'A' + 'a'); } };
struct Bad { T a{'A'}; T b{'B'}; Bad() { throw 1; } };
static void g() { T x('X'); T y('Y'); throw 2; }
struct M { M() { throw 3; } };
struct E : T { T t{'Q'}; M m; E() : T('P') {} };
static int cnt;
struct C { C() { if (++cnt == 3) throw 4; L('c'); } ~C() { L('~'); } };
int main() {
  try { Bad b; } catch (int i) { CHECK(i == 1); }
  CHECK(LOG("ABba"));
  try { g(); } catch (int i) { CHECK(i == 2); }
  CHECK(LOG("XYyx"));
  try { E e; } catch (int i) { CHECK(i == 3); }
  CHECK(LOG("PQqp"));
  try { C arr[4]; } catch (int i) { CHECK(i == 4); }
  CHECK(LOG("cc~~"));
  return done();
}
