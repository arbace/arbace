/* K3 (doc/core/SPEC.md §15.53): attributes that give a function's code, its symbol or its convention another shape than its C alone
   says: each refused by name, where they were read past. The mutant prints them, and the harness sees each. Judged by core-kernel
   c2r-objects-judge. Arbace's own, EPL-1.0. */
/* c2r-refused: copied: the function copied: its attribute copy */
/* c2r-refused: ask_copied: other_way, of attribute copy */
/* c2r-refused: trapping: the function trapping: its attribute optimize("trapv") */
/* c2r-refused: second: the function second: its attribute target("general-regs-only") */
/* c2r-refused: later: the function later: its attribute zero_call_used_regs */
/* c2r-refused: ask_other: a weak reference to nickname, which the unit does not define */
/* c2r-refused: (attributes): the alias label_c of the asm label label_s */
/* c2r-printed: read_number hardly */
/* c2r-mutant: attrs-past */
#define A(...) __attribute__((__VA_ARGS__))
struct four { unsigned long w[4]; };
extern int pattern(int, int) A(ms_abi);
/* of ms_abi by another's declaration: defined, and called */
A(copy(pattern)) int copied(int a, int b) { return a * 10 + b; }
extern int other_way(int, int) A(copy(pattern));
int ask_copied(void) { return other_way(3, 4) + 1; }
/* its sum past INT_MAX ends the program */
A(optimize("O1", "trapv")) int trapping(int a) { return a + 1; }
/* the second of two: no copy through xmm0; the registers a call may change 0 */
A(target("sse2"), target("general-regs-only")) void second(struct four *to, const struct four *from) { *to = *from; }
A(zero_call_used_regs("skip")) int later(int a);
A(zero_call_used_regs("all-gpr")) int later(int a) { return a + 1; }
/* another unit's object by another name */
static int nickname A(weakref("other_number"));
int ask_other(void) { return nickname + 1; }
/* the symbol is the label, not the name */
static int number = 5;
extern int label_c __asm__("label_s") A(alias("number"));
int read_number(void) { return number; }
/* more or less optimizing changes no result */
A(optimize("no-tree-vectorize", "-fno-gcse", 2)) int hardly(int a) { return a + 2; }
