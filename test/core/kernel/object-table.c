/* A static table printed by its common element (doc/core/SPEC.md §15.41): one form more than half the time, the others by their index;
   and the tables that stay written out: no such element, elements that differ in a bit no comparison of numbers sees (-0.0), in their
   last member alone, a short row, an automatic array.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-table.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: table-near */
/* c2r-mutant: table-last */
/* c2r-text: let mut c2r_a: [entry; 200] = [ */
/* c2r-text: let mut c2r_a: [f64; 40] = [0.0; 40]; */
/* c2r-text: c2r_a[7] = -0.0; */
/* c2r-text: let mut c2r_a: [u8; 96] = [0; 96]; */
/* c2r-text: let mut c2r_a: [i32; 30] = [-1; 30]; */
/* c2r-text: static mut half: [i32; 8] = [5, 5, 5, 5, 1, 2, 3, 4]; */
/* c2r-text: static mut brief: [i32; 6] = [0, 0, 0, 9, 0, 0]; */
/* c2r-no-text: let mut c2r_a: [u8; 60] */
/* c2r-no-text: let mut c2r_a: [i32; 40] */
struct entry { unsigned char kind; int next; int (*act)(int); const char *name; int left; };
static int inc(int v) { return v + 1; }
static int dec(int v) { return v - 1; }
/* a table of states: a range, then single ones over it; the last members alone differ in 60, 61 and 62 */
static struct entry table[200] = {
  [0 ... 199] = { .kind = 1, .name = "none" },
  [3] = { .kind = 2, .act = inc, .name = "inc" },
  [4] = { .kind = 2, .act = dec, .name = "dec" },
  [60] = { .kind = 1, .name = "none", .left = 1 }, [61] = { .kind = 1, .name = "none", .left = 2 }, [62] = { .kind = 1, .name = "none", .left = 3 },
  [199] = { .kind = 9, .next = 3, .name = "last" },
};
int run(int i, int v) { struct entry *e = &table[i]; return e->act ? e->act(v) : e->kind * 1000 + e->next * 100 + e->left * 10 + e->name[0]; }
void change(int i) { table[i].left = i; table[i].act = inc; }

/* zeros of both signs, a value and a NaN */
double real[40] = { [7] = -0.0, [9] = 1.5, [11] = __builtin_nan("") };
/* a string at the head of its room; one that fills a third of it (written out, the block no shorter); an empty one */
char room[96] = "short";
char third[60] = "a string of thirty letters or so";
static char empty_room[33] = "";
int room_left(void) { int n = 0; for (int i = 0; i < 96; i++) n += room[i] == 0; for (int i = 0; i < 33; i++) n += empty_room[i] == 0; return n; }

/* rows of rows: the common row whole, one with a table of its own */
static int grid[20][30] = { [4] = { [0 ... 29] = -1, [2] = 4, [29] = 5 }, [19] = { [7] = 7 } };
int cell(int i, int j) { return grid[i][j]++; }

/* a member that is a table, in a structure and a union */
struct deep { int lead; union { int words[25]; char bytes[100]; } u; struct { short code; char pad; long wide; } row[50]; };
struct deep deep = { 1, { .words = { [24] = 24 } }, { [0 ... 49] = { -1, 0, 1L << 40 }, [48] = { 48, 1, 0 } } };

/* addresses, its own among them: the list's heads */
struct head { struct head *next, *prev; };
struct head heads[24] = { [0 ... 23] = { 0, 0 }, [5] = { &heads[5], &heads[6] }, [6] = { &heads[5], 0 } };
int *stops[32] = { [0 ... 31] = &grid[0][1], [30] = &grid[4][2], [31] = 0 };

/* exactly half; a row too short to gain */
int half[8] = { 5, 5, 5, 5, 1, 2, 3, 4 };
int brief[6] = { [3] = 9 };

/* a function's own static, and an automatic array (each of its elements written where it stands) */
int calls(int i) {
  static short seen[64] = { [0 ... 63] = 3, [10] = 30, [63] = -3 };
  int here[40] = { i, [20] = i + 1 };
  here[i & 31] += seen[i & 63]++;
  int n = 0;
  for (int k = 0; k < 40; k++) n = n * 3 + here[k];
  return n;
}
