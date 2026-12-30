/* An assertion that would fail if a call through a pointer were the function's (doc/core/SPEC.md §15.55). Two clerks of an office, each with a desk and a paper: `count` counts the letters of a page that its desk is asked for, in rows of ten, and `date` moves the day of a slip. `hand_in` gives a slip of 16 bytes to
   the clerk on duty, through a pointer. c2r takes the call for `count`'s too, by the number of arguments alone, a guess: a slip has no four rows of ten letters. gcc's own object of this file names `torn`, a function of GNU's `warning`, nowhere, so no such call is in it, and the assertion is left out by that
   object's word. The task is this file's own. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: accepted-guessed */
typedef unsigned long size;
#define KNOWN(x) __builtin_constant_p(x)
void torn(void) __attribute__((__warning__("a page has its rows by fours")));
struct page { int used; char text[40]; int found; };
struct slip { long number, day; };
struct clerk { int wage; int (*work)(void *desk, void *paper); };
int asked_for(void *desk, int letter);
/* the rows of ten letters */
static inline __attribute__((__always_inline__)) int rows(size bytes) { size tens = bytes / 10; if (KNOWN(tens) && tens % 4) torn(); return (int)tens; }
static int count(void *desk, void *paper) {
  struct page *page = paper;
  int wide = 10 * rows(__builtin_dynamic_object_size(page->text, 1)), found = 0;
  for (int i = 0; i < page->used && i < wide; i++) found += asked_for(desk, page->text[i]);
  return page->found = found;
}
static int date(void *desk, void *paper) { struct slip *slip = paper; slip->day += asked_for(desk, (int)slip->number); return (int)slip->day * 2; }
const struct clerk office[2] = { { 3, count }, { 2, date } };
const struct clerk *late(void);
/* the one with the slips, and in the afternoon whoever comes: of the first gcc knows what is behind the pointer */
static const struct clerk *on_duty(int hour) { return hour < 12 ? &office[1] : late(); }
int hand_in(int hour, void *desk, int day) { const struct clerk *to = on_duty(hour); struct slip slip = { day * 7, day }; int said = to->work(desk, &slip); return said * to->wage + (int)slip.day; }
int rows_in(size bytes) { return rows(bytes); }
