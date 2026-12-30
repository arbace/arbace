/* A character where C wrote one (doc/core/SPEC.md §15.48, rule 11): a byte compared with it or with a number of a byte, as bytes, a label of a
   switch over a byte; and where not: C's own number, a number no byte holds, an int's comparison, a signed char's.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-plain-chars.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: char-any */
/* c2r-text: == b'a' */
/* c2r-text: >= b'0' */
/* c2r-text: b'x' | b'X' => */
/* c2r-text: b'\n' */
/* c2r-text: as i32 == 300 */
/* c2r-no-text: as i32 == 10 */
/* c2r-text: as i32 > -1 */
int kind(const char *s) {
  if (*s == 'a') return 1;
  if (*s >= '0' && '9' >= *s) return 2;
  if (*s == '\n' || *s == '\\' || *s == '\'') return 3;
  if (*s == 10) return 4;
  if (*s == '\0') return 5;
  return *s != ' ' ? 6 : 7;
}
int wider(const char *s) { return (*s == 300) + (*s < 300) * 10 + (*s > -1) * 100 + (*s == -56) * 1000 + (*s == 200) * 10000; }
int label(char c) { switch (c) { case 'x': case 'X': return 16; case '0' ... '7': return 8; case 9: return 9; default: return 0; } }
int whole(int c) { return (c == 'a') + (c == 'a' + 256) * 2 + (c == '\377') * 4; }
int marks(const unsigned char *p, signed char q) { return (*p == 'a') + (q == 'a') * 2 + (q < '0') * 4; }
