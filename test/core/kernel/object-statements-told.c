/* What the C shim holds of a unit whose functions are all in Rust (doc/core/SPEC.md §15.38): asm statements that no rule covers, here for a structure in the register `a` names, and a static whose section Rust would name otherwise.
   The unit isn't whole, and its line and its table name them: many of one reason by their number and four names. A post office's scales. Judged against gcc's object of this
   file, linked with object-statements-told.main.c. Arbace's own, EPL-1.0. */
/* c2r-told: ok, all functions in Rust; in C: the static drawer: the section "own,\"aw\",@progbits #", whose name the assembler reads as more than a name, 6 statements in light, heavy, tall, wide and 1 more: the operand p of constraint a, its type in no general register (a structure or union: under another letter than r) */
/* c2r-in-c: static drawer, statement light, statement heavy, statement tall, statement wide, statement both, statement both */
/* c2r-statics: drawer */
/* c2r-mutant: left-statements */
/* c2r-mutant: static-silent */
typedef unsigned long u64;
struct parcel { unsigned grams, inches; };
static int drawer __attribute__((section("own,\"aw\",@progbits #"))) = 5;

/* taken: a structure under `r` */
u64 plain(struct parcel p) { u64 v; __asm__("leaq 7(%1), %0" : "=r"(v) : "r"(p)); return v; }
u64 light(struct parcel p) { u64 v; __asm__("leaq 1(%1), %0" : "=r"(v) : "a"(p)); return v; }
u64 heavy(struct parcel p) { u64 v; __asm__("movq %1, %0\n\tshrq $4, %0" : "=&r"(v) : "a"(p) : "cc"); return v; }
u64 tall(struct parcel p) { u64 v; __asm__("movq %1, %0\n\tshrq $32, %0" : "=&r"(v) : "a"(p) : "cc"); return v; }
u64 wide(struct parcel p) { u64 v; __asm__("movq %1, %0\n\tnotq %0" : "=&r"(v) : "a"(p)); return v; }
u64 both(struct parcel p)
{
	u64 v, w;
	__asm__("leaq 2(%1), %0" : "=r"(v) : "a"(p));
	__asm__("leaq 3(%1,%1), %0" : "=r"(w) : "a"(p));
	return v ^ w;
}
int pull(void) { return drawer++; }
