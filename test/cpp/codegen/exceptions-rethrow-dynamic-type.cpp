// [expr.throw]/3, [except.throw]/2 (`throw;` rethrows the exception object itself, its dynamic type kept), [except.handle]/3
// (catch by reference to base), `throw b;` throws a copy of the static type B (slicing). Standard output: "ok", exit 0.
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
struct B { virtual char id() const { return 'B'; } virtual ~B() {} };
struct D : B { char id() const override { return 'D'; } };
int main() {
  try {
    try { throw D(); } catch (B& b) { L(b.id()); throw; }
  } catch (D& d) { L('d'); } catch (B&) { L('b'); }
  CHECK(LOG("Dd"));
  try {
    try { throw D(); } catch (B b) { L(b.id()); throw; }
  } catch (D& d) { L(d.id()); } catch (B&) { L('b'); }
  CHECK(LOG("BD"));
  try {
    try { throw D(); } catch (B& b) { throw b; }
  } catch (D&) { L('x'); } catch (B& b) { L('s'); L(b.id()); }
  CHECK(LOG("sB"));
  return done();
}
