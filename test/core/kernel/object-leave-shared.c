/* What the C shim and the Rust of one object share, by symbols and declarations (C2R_LEAVE=1, doc/core/SPEC.md §15.38): the length of an
   array the shim only declares, an object whose declaration defines its type, several of one such declaration, a function declared by a
   typedef's name, an inline definition that has no symbol, and names that no other file of this file's name makes. Judged against gcc's
   object of this file: its symbols and the harness's run (object-leave-shared.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-statics: places */
/* c2r-refused: __builtin_frame_address of a level that is not the constant 0: no caller's frame is known */
/* c2r-text: c2r_obj_f691ec82_one */
/* c2r-shim-no-text: static fn_t helper */
/* c2r-mutant: shim-lengths */
/* c2r-mutant: alias-record */
/* c2r-mutant: shim-group */
/* c2r-mutant: left-inline */
/* c2r-mutant: left-typedef */
/* c2r-mutant: unit-digest */
#define N(a) ((int)(sizeof(a) / sizeof((a)[0])))

/* the Rust's: an external table, and an internal one that the shim's own, whose initializer names both, points to */
int steps[] = { 1, 2, 3 };
static int own[] = { 4, 5 };
static int *const places[] = { &steps[1], &own[1], &steps[2] };

/* the type defined by the object's own declaration */
static struct one { int a; } one = { 6 };
/* and by one of several names: shared, the Rust's alone, external */
static struct many { int a; } first = { 7 }, second = { 8 }, row[2];
struct outer { int a; } left_out = { 9 }, *seen = &left_out;
static struct { enum { LOW, HIGH = 5 } k; } plain = { HIGH }, other = { LOW };

typedef int fn_t(int);
static fn_t helper;

/* no symbol of this object's: the harness defines both */
inline int common(int a) { return a * 2 + ((unsigned long)__builtin_frame_address(1) == 0x1d1); }
extern inline __attribute__((gnu_inline)) int gnu(int a) { return a * 3 + ((unsigned long)__builtin_frame_address(1) == 0x1d1); }

/* refused (the frame's address) */
int mixed(int i)
{
	int n = (unsigned long)__builtin_frame_address(1) == 0x1d1;
	for (i = 0; i < N(steps); i++) n += steps[i];
	for (i = 0; i < N(places); i++) n += *places[i];
	one.a++; first.a++; row[1].a++; left_out.a++;
	return n + helper(1) + plain.k;
}

static int helper(int a) { static int calls; return calls += a; }

int use(void)
{
	return one.a + first.a * 10 + second.a * 100 + row[1].a * 1000 + seen->a + other.k + helper(2) + common(1) + gnu(1) + *places[0] + own[0];
}
fn_t *common_at(void) { return common; }
fn_t *gnu_at(void) { return gnu; }
