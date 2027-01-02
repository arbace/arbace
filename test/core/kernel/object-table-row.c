/* The address of a row of a table of the unit's own, at an index that the running program chose: gcc 15.2 has the rest of the table from there, reckoned as the program runs, where the size is asked or an inline function asks it
   (doc/core/SPEC.md §15.83). A ferry's tide table, written from that idea alone; judged with object-table-row.main.c, against gcc 15.2's object. Arbace's own. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: run-offset */
typedef unsigned long size;
struct tide { unsigned short hour, height; };
static const struct tide tides[2][3] = { { { 1, 20 }, { 7, 4 }, { 13, 22 } }, { { 2, 18 }, { 8, 6 }, { 14, 19 } } };
static struct tide drawn[4][2] = { { { 1, 5 }, { 7, 9 } }, { { 2, 6 }, { 8, 1 } }, { { 3, 7 }, { 9, 2 } }, { { 4, 8 }, { 10, 3 } } };
/* the heights of N tides from a place in a table on, a hundred times, and one for each that the table no longer has there; -1 where nobody knows how many it has */
static inline __attribute__((__always_inline__)) long heights(const void *from, size n) {
  size room = __builtin_dynamic_object_size(from, 0), there = room / sizeof(struct tide);
  const struct tide *tide = from;
  long sum = 0;
  if (room == (size)-1) return -1;
  for (size i = 0; i < n; i++) sum += i < there ? 100 * tide[i].height : 1;
  return sum;
}
/* a height drawn anew: a table that nothing writes would be a constant in the Rust (doc/core/SPEC.md §15.3) */
void redraw(unsigned at, unsigned short height) { drawn[at][1].height = height; }
long day(unsigned char which) { return heights(tides[which], 3); }
long from_hour(unsigned char which, unsigned hour) { return heights(&tides[which][hour], 3); }
long pair(unsigned at) { return heights(drawn[at], 2); }
long by_step(unsigned at) { return heights(drawn + at, 2); }
long whole_day(unsigned char which) { return heights(&tides[which], 3); }
long left(unsigned at) { return __builtin_dynamic_object_size(drawn[at], 0); }
