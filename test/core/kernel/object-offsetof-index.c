/* asm1-1226 (doc/core/SPEC.md §15.3): `offsetof (T, member[i])` with an index that is no constant, GNU C's: the size of a shelf
   with a row of i numbers at its end. The index's effects are the program's, once; a negative one is before the member. */
/* c2r-mutant: offset-base */
/* (the row begins at 20, before the end of the structure, 24) */
struct shelf { char mark; long number; short depth; int row[]; };
struct cell { int a; short b[4]; };
struct grid { char tag; struct cell cells[3][5]; };
static int calls;
static int next(int i) { calls++; return i + 1; }
/* so many shelves for so many books, each of them as long as the others */
int shelves(int books, int many) { return many * (int)__builtin_offsetof(struct shelf, row[books / many]); }
unsigned long at(int i, unsigned char j, long k) { return __builtin_offsetof(struct grid, cells[i][j].b[k]); }
unsigned long mixed(int j) { return __builtin_offsetof(struct grid, cells[2][j].b[1]); }
unsigned long whole(void) { return __builtin_offsetof(struct grid, cells[1][2].b[3]); }
unsigned long once(int i) { return __builtin_offsetof(struct shelf, row[next(i)]); }
int called(void) { return calls; }
