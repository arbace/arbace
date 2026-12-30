/* A file's statics chosen by a condition c2r has no answer for, a function's or an object's address against none, where both arms are the same constant (doc/core/SPEC.md §15.39, rule 8): a theatre's bells, one that another house may lend (weak). The condition does nothing, so the static is that constant; `either`, of
   two arms that differ, stays the C shim's. Judged against gcc's object of this file, linked with object-static-arms.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: either */
/* c2r-mutant: static-arms */
struct hall { int rows; short seats[4]; } hall = { 4, { 12, 14, 16, 18 } };
int gong(int n) { return n * 3; }
static int chime(int n) { return n + 100; }
__attribute__((weak)) int lent(int n) { return -n; }
typedef int bell(int);
struct evening { bell *first; const void *any; short *seat; long price; } evenings[] = {
  { chime == (bell *)0 ? chime : chime, (void *)gong ? (void *)gong : (void *)gong, &hall ? &hall.seats[2] : &(&hall)->seats[2], &hall ? 25 : 5 * 5 },
  { lent == (bell *)0 ? lent : lent, lent ? &hall : &hall, 0, 1 },
};
bell *either = chime ? chime : gong;
int ring(int i, int n) { return evenings[i & 1].first(n) + either(n); }
