/* The address behind a constant index one past the array, `&shelf[4].part.hi` (doc/core/SPEC.md §15.43): an end, in a function and as a static's
   initializer. Under Rust's index rustc refused the unit. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-addr-end.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: addr-check */
struct part { unsigned short lo, hi; };
struct shelf { int height; struct part p; unsigned char rows[3]; };
struct shelf shelves[4]; static struct part grid[3][2];
struct part *const last = &shelves[4].p;
unsigned char *const rows_end = shelves[4].rows;
#define AT(p, q) ((long)((const char *)(p) - (const char *)(q)))

long member(void) { return AT(&shelves[4].p.hi, shelves); }
long rows(void) { return AT(shelves[4].rows, shelves) + 1000 * AT(&shelves[4].rows[3], shelves); }
long cells(void) { return AT(&grid[3][0].hi, grid) + 1000 * AT(&grid[2][2].hi, grid); }
long kept(void) { return AT(last, shelves) + 1000 * AT(rows_end, shelves); }
