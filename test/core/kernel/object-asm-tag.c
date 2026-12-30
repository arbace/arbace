/* An outlined statement's operand of a type that only the declaration of an object defines, `struct slot { .. } first;` (doc/core/SPEC.md §15.38): the object is the
   Rust's, and the C shim prints the definition in an `extern` of no object, as for what else it holds. A structure, a static object's, a union a pointer's
   declaration defines, one within another's definition, one that holds another such, one read through a pointer.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-asm-tag.main.c. Arbace's own, EPL-1.0. */
/* c2r-asm: shim */
/* c2r-text: c2r_stmt_ */
/* c2r-mutant: shim-tag-stmt */
struct slot { unsigned long v; } first = { 40 };
static struct pin { unsigned int v; } own = { 3 };
union mix { unsigned int v; int s; } *at;
struct deep { long pad; struct low { unsigned int v; } in; } outer = { 1, { 2 } };
struct leaf { unsigned int v; } leaf = { 5 };
struct stem { struct leaf on; } stem = { { 6 } };
static int calls;
static void note(void) { calls++; }
unsigned int turned(unsigned int n) { struct pin r = { n + own.v++ }; note(); __asm__("notl %0" : "+r"(r)); return r.v; }
int less(int n) { union mix r = { .s = n }; at = &r; note(); __asm__("negl %0" : "+r"(r) : : "cc"); at = 0; return r.s; }
unsigned int low(void) { struct low r = outer.in; note(); __asm__("notl %0" : "+r"(r)); return r.v; }
unsigned int held(void) { struct stem r = stem; note(); __asm__("notl %0" : "+r"(r)); return r.on.v + leaf.v; }
unsigned long added(struct slot *p, unsigned long n) { note(); __asm__("addq %1, %0" : "+m"(p->v) : "r"(n) : "cc"); return p->v + calls; }
