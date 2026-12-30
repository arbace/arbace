/* A static's function pointer asked whether it is there, inside a statement that is one unsafe block: the store into another static, the arguments of
   a call, a value given back. `S.f.is_some()` borrows S, which rustc refuses for a static mut (static_mut_refs), so the pointer is copied out first
   (doc/core/SPEC.md §15.6.7). Members, elements, a whole static, an aligned one, one of another unit. Judged against gcc's object of this file, linked with
   object-hook-asked.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: tidy-ask */
/* c2r-text: }.is_some() as u8 */
/* c2r-text: }.is_none() */
typedef int (*bell)(int);
struct tower { bell noon, night, alarm; int height; };
struct seen { _Bool noon, night, alarm; unsigned char row; int sum; };
int note(int a, int b, int c);
extern struct tower abbey;
extern bell sexton;
struct tower chapel;
struct seen seen;
static bell row[4];
static _Alignas(64) struct tower minster;
static bell only;
static int ding(int v) { return v + 1; }
static int dong(int v) { return v * 2; }
void hang(int k) {
  chapel.noon = k & 1 ? ding : 0; chapel.night = k & 2 ? dong : 0;
  minster.alarm = k & 4 ? ding : 0; row[k & 3] = k & 1 ? dong : 0; only = k & 2 ? ding : 0;
}
void look(int i) {
  seen.noon = chapel.noon; seen.night = abbey.night; seen.alarm = minster.alarm;
  seen.row = row[i & 3] != 0; seen.sum = (only != 0) * 10 + !sexton;
}
int tell(int i) { return note(chapel.night != 0, row[i & 3] == 0, only != 0 && !abbey.alarm); }
_Bool there(void) { return only; }
int missing(void) { return !minster.alarm; }
int strike(int v) { return only ? only(v) : sexton ? sexton(v) : -v; }
int code(void) { return seen.noon + seen.night * 2 + seen.alarm * 4 + seen.row * 8 + seen.sum * 16; }
