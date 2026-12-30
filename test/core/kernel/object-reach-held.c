/* What a cut on tokens alone can lose (doc/core/SPEC.md §15.40; arbace.kernel.c2r.reach): names in parentheses, objects declared like
   functions, names an asm string spells in C's way, a pragma inside a declaration nothing names, an assertion whose message has a
   dropped name. Its harness prints what the kept ones do. Arbace's own, EPL-1.0. */
/* c2r-reached: 25 */
/* c2r-mutant: reach-static */
/* c2r-mutant: reach-prototype */
/* c2r-mutant: reach-strings */
/* c2r-mutant: reach-pragma */
typedef int num;
struct cell { num v; };
/* objects of the unit, though each looks like a call or a prototype */
num (alone);
struct cell (boxed);
num beside, asked_for(num);
num *(pointer);
/* definitions whose names stand in parentheses, each after a declaration that has the name bare */
static num plus_one(num);
static num (plus_one(num x)) { return x + 1; }
static num pair[2];
static num other[2], (pair[2]) = { 5, 6 };
static num late;
static num (__attribute__((unused)) late) = 9;
num names(num x) { return plus_one(x) * 100 + pair[1] * 10 + late; }
/* a name in two literals, after an escape, and by its bytes' numbers: the declarations stay, which the count of items says */
num add_4(num x);
num add_6(num x);
num add_7(num x);
static num layout(num x) { return x - 1; }                                   /* left out: a message has its name */
num joined(num x)
{
	num r;
	__asm__("call add" "_4" : "=a"(r) : "D"(x) : "rcx", "rdx", "rsi", "r8", "r9", "r10", "r11", "cc", "memory");
	return r;
}
__asm__(".pushsection .data\n.globl by_name\n.balign 8\nby_name:\n\t.quad\tadd_6\n\t.quad \141dd_\x37\n.popsection\n");
/* the packing ends inside a declaration nothing names */
#pragma pack(1)
struct tight { char c; num i; };
struct unnamed { char c;
#pragma pack()
	num i; };
struct loose { char c; num i; };
_Static_assert(sizeof(struct loose) == 8, "the layout");
struct tight tight_one;
struct loose loose_one;
num sizes(void) { return sizeof(struct tight) * 10 + sizeof(struct loose); }
