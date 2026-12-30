/* A string literal written where it stands (doc/core/SPEC.md §15.48, rule 8); and where it keeps its static: a NUL inside, a byte that is no
   ASCII character, the literal at two places, __func__ twice, a wide one, an array of its own; and where an array of
   the unit holds the same bytes (named, plain, __func__): an object of its own, never the literal.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-plain-strings.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: plain-str-nul */
/* c2r-mutant: plain-str-twin */
/* c2r-text: c"plain\n\"quoted\"\t\\".as_ptr() as *mut u8 */
/* c2r-text: *b"nul\0in\0"; */
/* c2r-text: *b"shared\0"; */
/* c2r-text: name: c"first".as_ptr() as *mut u8 */
/* c2r-no-text: *b"first */
extern int note(const char *s, int n);
struct named { const char *name; int n; };
static struct named table[3] = { { "first", 1 }, { "second", 2 }, { "shared", 3 } };
static char own[] = "own";
int plain(int k) { return note("plain\n\"quoted\"\t\\", 13) + note(k ? "yes" : "no", 2 + (k != 0)) + note("", 0); }
int nul(void) { return note("nul\0in", 6); }
int bytes(void) { return note("\x01\x7f\x80\xff", 4) + note("caf\xc3\xa9", 5); }
int shared(void) { return note("shared", 6) + note(table[2].name, 6); }
int same(void) { const char *a = __func__, *b = __func__; return (a == b) * 10 + a[0]; }
int walk(int i) { own[0] ^= 1; return note(table[i].name, table[i].n) + own[0] + note(own, 3); }
int each(void) { int n = 0; const char *was = 0; for (int i = 0; i < 3; i++) { const char *s = "steady"; n += was == s; was = s; } return n; }
int wide(void) { const int *w = L"wide"; return w[0] + w[3]; }
static const char named[] = "a name";
static char plain_[] = "plain";
int apart(void) { const char *p = "a name", *q = "plain", *r = "apart"; return (p == named) + 2 * (q == plain_) + 4 * (r == __func__) + (named[2] == p[2]) * 8 + (plain_[1] == q[1]) * 16; }
