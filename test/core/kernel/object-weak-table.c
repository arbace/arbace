/* The address of a name that is weak and that this unit does not define, in a static's initializer (doc/core/SPEC.md §15.20): 0 where no unit defines it, which the linker alone knows. A table that is not
   const is Rust's, a `static mut` that something else may write, `#[used]`; a const one, whose value rustc would know, and a compound literal are the C shim's. The dials of a weather hut, some of them not
   put up. Judged against gcc's object of this file, linked with object-weak-table.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: core::arch::global_asm!(".weak rain"); */
/* c2r-text: core::arch::global_asm!(".weak wind"); */
/* c2r-text: core::arch::global_asm!(".weak tap"); */
/* c2r-text: #[used] */
/* c2r-statics: painted shelf */
/* c2r-mutant: weak-table */
/* c2r-mutant: weak-strong */
/* c2r-mutant: weak-const */
/* c2r-mutant: weak-used */
struct face { int marks; const char *unit; };
struct dial { struct face face; int reads; };
extern struct dial wind __attribute__((weak));       /* the harness's */
extern struct dial rain __attribute__((weak));       /* nobody's */
extern int tap(int) __attribute__((weak));           /* nobody's */
extern int turn(int) __attribute__((weak));          /* the harness's */
static struct dial warmth = { { 50, "C" }, 21 };

static struct dial *hut[] = { &wind, &warmth, &rain };
static int own(int x) { return x - 1; }
static int (*needles[])(int) = { own, turn, tap };
/* as a number, among others */
static struct { int hook; unsigned long at; } plate[2] = { { 4, (unsigned long)&wind }, { 5, (unsigned long)&rain } };
/* const, and one in a literal */
static struct face *const painted[] = { &rain.face, &wind.face };
static struct { int n; struct dial **row; } shelf = { 2, (struct dial *[]){ &wind, &rain } };

/* the inspector gets all three and may move a dial: a table that nobody could write gcc puts among the read-only ones, a `static mut` stays in .data */
extern int inspect(struct dial **dials, int (**hands)(int), unsigned long *first);
int inspected(void) { return inspect(hut, needles, &plate[0].at); }

/* at a place the compiler knows, and at any */
int rain_is_up(void) { return hut[2] != 0; }
int wind_is_up(void) { return hut[0] != 0; }
int tap_is_up(void) { return needles[2] != 0; }
int marks(int i) { return hut[i] ? hut[i]->face.marks : -1; }
int push(int i, int x) { return needles[i] ? needles[i](x) : -7; }
int hooked(int i) { return plate[i].at ? plate[i].hook : 0; }
int rain_hook(void) { return plate[1].at == 0; }
int paint(int i) { return painted[i] ? painted[i]->marks : -2; }
int shelved(int i) { return shelf.row[i] ? shelf.row[i]->reads : -3; }
