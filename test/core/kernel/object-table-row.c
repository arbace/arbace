/* The address of a row of a table of the unit's own, at an index that the running program chose: gcc 15.2 has the rest of the table from there, reckoned as the program runs, where the size is asked or an inline function asks it
   (doc/core/SPEC.md §15.83). A ferry's tide table, written from that idea alone; judged with object-table-row.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: run-offset */
typedef unsigned long size;
struct tide { unsigned short hour, height; };
static const struct tide tides[2][3] = { { { 1, 20 }, { 7, 4 }, { 13, 22 } }, { { 2, 18 }, { 8, 6 }, { 14, 19 } } };
static struct tide drawn[4][2];
void *board(size n) __attribute__((__alloc_size__(1)));
void past_the_table(size asked, size left);
void chalk(void *to, const void *from, size n);
static inline __attribute__((__always_inline__)) void *copied(const void *from, size n) {
  if (n > __builtin_dynamic_object_size(from, 0)) past_the_table(n, __builtin_dynamic_object_size(from, 0));
  void *to = board(n);
  if (to) chalk(to, from, n);
  return to;
}
void *day(unsigned char which) { return copied(tides[which], 3 * sizeof(struct tide)); }
void *from_hour(unsigned char which, unsigned hour) { return copied(&tides[which][hour], sizeof(struct tide)); }
void *pair(unsigned at) { return copied(drawn[at], sizeof drawn[0]); }
void *by_step(unsigned at) { return copied(drawn + at, sizeof drawn[0]); }
void *whole_day(unsigned char which) { return copied(&tides[which], sizeof tides[0]); }
long left(unsigned at) { return __builtin_dynamic_object_size(drawn[at], 0); }
