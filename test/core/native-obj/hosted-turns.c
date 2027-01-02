/* Our own writing: small counted loops over a function's own arrays and over constant tables, written out in a program's code; and those that aren't what they look like.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: unroll-written
 * nobj-mutant: unroll-short
 * nobj-mutant: table-sign
 * nobj-mutant: table-changed
 */
typedef unsigned long long u64; typedef unsigned u32;
static const unsigned char pick[3][8] = {{3, 1, 0, 2, 7, 6, 5, 4}, {2, 0, 3, 1, 5, 4, 7, 6}, {7, 6, 5, 4, 3, 2, 1, 0}};
static const u32 k[8] = {0x80000001u, 5, 7, 9, 0xffffffffu, 11}; static const signed char down[4] = {-1, -128, 127, -5}; static const short half[4] = {-300, 300, -32768, 32767};
static const char *const names[3] = {"one", "two", "three"};
static u32 changed[4] = {1, 2, 3, 4}; extern const u32 elsewhere[4];
void change(int i, u32 v) { changed[i & 3] = v; }
u64 mixed(const u64 *p, u32 s) {
  u64 w[8], z[8] = {0}; u32 e[8]; int i;
  for (i = 0; i < 8; i++) __builtin_memcpy(&w[i], p + i, 8);
  for (i = 7; i >= 0; i--) e[i] = s * k[i];
  for (int r = 0; r < 3; r++) for (i = 0; i < 8; i += 1) z[pick[r][i]] ^= w[pick[(r + 1) % 3][i]] + e[i];
  return z[0] * 3 + z[1] * 5 + z[2] * 7 + z[3] * 11 + z[4] * 13 + z[5] * 17 + z[6] * 19 + z[7] * 23 + i;
}
long signs(long a) { long t[4]; for (int i = 0; i < 4; i++) t[i] = a * down[i] + half[i]; return t[0] - t[1] * 3 + t[2] * 5 - t[3] * 7; }
/* its number written by its body; left early; begun by what isn't known; gone round by a type's width; not a turn at all */
long skips(long a) { long t[16] = {0}; for (int i = 0; i < 16; i++) { t[i] = a + i; if (t[i] & 1) i++; } long s = 0; for (int i = 0; i < 16; i++) s = s * 3 + t[i]; return s; }
long steps(long a) { long t[12] = {0}, s = 0; for (int i = 0; i < 12; i++) { t[i] = a * i; i += 2; } for (int i = 0; i < 12; i++) s = s * 3 + t[i]; return s; }
int leaves(int a) { int t[8], i; for (i = 0; i < 8; i++) { t[i] = a * i; if (t[i] > 40) break; } return i * 100 + t[0]; }
int from(int n) { int t[8] = {0}, s = 0; for (int i = n; i < 8; i++) t[i] = i * n; for (int i = 0; i < 8; i++) s = s * 7 + t[i]; return s; }
int wraps(int a) { int t[8] = {0}, s = 0, n = 0; for (unsigned char i = 252; i; i++) t[i & 7] = a + i, n++; for (int i = 0; i < 8; i++) s = s * 7 + t[i]; return s * 10 + n; }
int never(int a) { int t[4] = {a, 2, 3, 4}; for (int i = 4; i < 4; i++) t[i] = 9; return t[0] + t[1] * t[2] - t[3]; }
int calls(int (*f)(int), int a) { int t[4], s = 0; for (int i = 0; i < 4; i++) t[i] = f(a + i); for (int i = 3; i >= 0; i--) s = s * 11 + t[i]; return s; }
/* tables: one that is written to, one with addresses, one from elsewhere, past what is given, of a function's own */
u32 of_tables(int j) { static const u32 own[3] = {70, 80}; static u32 kept[2] = {5, 6}; kept[1]++; return changed[1] * 3 + names[1][0] + elsewhere[2] * 5 + k[6] + own[1] * 7 + own[2] + kept[1] * 1000 + k[j & 7]; }
/* a copy of a few bytes whose place is reckoned by a statement of its own */
u32 copied(const unsigned char *p, int n) { u32 t[4]; int at = 0; for (int i = 0; i < 4; i++) __builtin_memcpy(&t[i], ({ const unsigned char *q = p + at; at += n; q; }), 4); return t[0] * 3 + t[1] * 5 + t[2] * 7 + t[3]; }
