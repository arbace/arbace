/* An element of a row, in a table of rows, by a number of the running program's for the row, the place in it or both: the closest part is that row to gcc 15.2, with -fstrict-flex-arrays=3 and without it (doc/core/SPEC.md §15.83), where the row alone,
   moved on, is in the whole table. A table of rows that stands last is the same, but one of no rows without the option. An egg box, written from that idea alone; judged with object-bytes-eggs.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-mutant: run-row-part */
/* c2r-mutant: run-row-loose */
#define ROOM(p) (long)__builtin_dynamic_object_size(p, 1)
typedef unsigned long size;
struct box { int hens; char eggs[5][6]; char lid[10]; short stamp; };
struct tray { int hens; char eggs[3][8]; };
void *packed(size n) __attribute__((__alloc_size__(1)));
long third_egg(struct box *b, int row) { return ROOM(&b->eggs[row][2]); }
long any_egg(struct box *b, int row, int egg) { return ROOM(&b->eggs[row][egg]); }
long fourth_row(struct box *b, int egg) { return ROOM(&b->eggs[3][egg]); }
long whole_row(struct box *b, int row) { return ROOM(b->eggs[row]); }
long on_a_tray(struct tray *t, int row, int egg) { return ROOM(&t->eggs[row][egg]); }
long first_of_tray(struct tray *t, int egg) { return ROOM(&t->eggs[0][egg]); }
long packed_egg(size n, int row, int egg) { struct tray *t = packed(n); return ROOM(&t->eggs[row][egg]); }
/* kept, and moved on by the unit's number */
long next_egg(struct box *b, int row, int egg) { char *e = &b->eggs[row][egg]; e++; return ROOM(e); }
