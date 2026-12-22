/* K3 (doc/core/SPEC.md §15.20): the order of a unit's file-scope asm statements, each an entry of one section, as two initcalls of one
   level are: C's object holds them in the source's order, and rustc keeps none between two global_asm! items. Its harness reads
   the section. Arbace's own, EPL-1.0. */
/* c2r-mutant: fasm-order */
static __attribute__((used)) int third(void) { return 3; }
int first(void) { return 1; }
static __attribute__((used)) int second(void) { return 2; }
#define ENTRY(f) asm(".pushsection order_entries, \"aw\"\n.balign 8\n.quad " #f "\n.popsection")
ENTRY(third);
ENTRY(first);
ENTRY(second);
asm(".pushsection order_entries, \"aw\"\n.quad 0\n.popsection");
ENTRY(first);
int order_count(void) { return 5; }
