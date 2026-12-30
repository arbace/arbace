/* K3 (doc/core/SPEC.md §15.53): attributes whose symbol, section or code the printed Rust would lack, each refused by name. Read only: gcc for
   musl has no ifunc, and a symbol's version asks the linker for its list; so no run and no mutant. Judged by core-kernel c2r-objects-judge. Arbace's own, EPL-1.0. */
/* c2r-refused: the function chosen: its attribute ifunc */
/* c2r-refused: the object shared: its attribute common */
/* c2r-refused: the object kept: its attribute persistent */
/* c2r-refused: the object left: its attribute noinit */
/* c2r-refused: the object like: its attribute copy */
/* c2r-refused: the alias inner, declared in a block alone */
/* c2r-refused: #pragma GCC optimize ("trapv") */
/* c2r-refused: #pragma GCC target ("general-regs-only") */
/* c2r-refused: versioned: the function versioned: its attribute symver */
/* c2r-refused: lanes: the function lanes: its attribute simd */
/* c2r-refused: wiped: the function wiped: its attribute strub */
/* c2r-refused: ask_wiped: wiped_too, of attribute strub */
/* c2r-refused: padded: the function padded: its attribute patchable_function_entry */
/* c2r-printed: unpadded block */
#define A(...) __attribute__((__VA_ARGS__))
static int one(int a) { return a + 1; }
static void *choose(void) { return one; }
int chosen(int) A(ifunc("choose"));
int shared A(common);
int kept A(persistent) = 3;
int left A(noinit);
int placed A(section(".placed")) = 4;
int like A(copy(placed)) = 5;
int versioned(int) A(symver("versioned@V1"));
int versioned(int a) { return a + 1; }
A(simd) double lanes(double a) { return a + 1; }
A(strub("at-calls")) int wiped(int a) { return a + 1; }
extern int wiped_too(int) A(strub("at-calls"));
int ask_wiped(int a) { return wiped_too(a) + 1; }
A(patchable_function_entry(5, 2)) int padded(int a) { return a + 1; }
A(patchable_function_entry(0, 0)) int unpadded(int a) { return a + 1; }
static int behind = 6;
int block(void) { extern int inner A(alias("behind")); return inner; }
#pragma GCC optimize ("no-tree-vectorize")
#pragma GCC target ("avx2")
#pragma GCC optimize ("trapv")
#pragma GCC target ("general-regs-only")
