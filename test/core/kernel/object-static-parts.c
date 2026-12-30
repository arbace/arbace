/* A file's statics that hold the address of a part, or how far two parts of one object lie from each other, reached through a pointer that is itself a constant (doc/core/SPEC.md §15.39, rule 8): a harbour's board of berths, `(&harbour)->berths`, a part of another file's object, of a null
   pointer (an offset kept as a pointer), of a number, and numbers made of such. Judged against gcc's object of this file, linked with object-static-parts.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: static mut apart: i64 = 16; */
/* c2r-mutant: static-parts */
/* c2r-mutant: static-where */
struct berth { char mark; short depth[3]; };
struct harbour { int number; int tides[6]; struct berth berths[2]; union { int fee; char stamp[8]; }; };
extern struct harbour abroad; extern int buoys[];
struct harbour harbour = { 7, { 10, 11, 12, 13, 14, 15 }, { { 'a', { 1, 2, 3 } }, { 'b', { 4, 5, 6 } } }, { .stamp = "stamped" } };
static int chart[4][5] = { [2] = { 20, 21, 22 } };
struct harbour quay __attribute__((__aligned__(128))) = { 8, { 40, 41, 42 } };
struct rule { const char *name; void *at; int *tide; long far; };
struct rule rules[] = {
  { "own", &(&harbour)->berths[1].depth[2], (&harbour)->tides, &harbour.tides[5] - harbour.tides },
  { "none", &((struct harbour *)0)->tides[4], &(*&harbour).tides[2], (char *)&harbour.berths[1] - (char *)&harbour },
  { "abroad", (&abroad)->berths, &(&abroad)->fee, &(&abroad)->tides[1] - &(&abroad)->tides[4] },
  { .name = "number", .at = &((struct harbour *)4096)->berths[1].depth[1], .tide = &(&buoys[1])[2], .far = &chart[3] - &chart[1] },
};
long apart = (long)&harbour.tides[5] - (long)&(&harbour)->tides[1];
struct harbour *same = &*(struct harbour *)0;
int *quayed = &(&quay)->tides[2];
int *row = &(&chart[1])[1][2];
char *stamp = (&harbour)->stamp + 3;
unsigned long offset = (unsigned long)&((struct harbour *)0)->berths[1].depth;
unsigned long held = (unsigned long)&(&harbour)->tides[3];
int before = &harbour.tides[1] < &(&harbour)->tides[2], there = harbour.tides == &harbour.tides[0], first = &((struct harbour *)0)->number ? 1 : 2, both = &harbour.tides[2] - &harbour.tides[1] && &((struct harbour *)0)->tides;
int chart_at(int i) { return chart[i / 5 % 4][i % 5]; }
