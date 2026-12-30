/* K3 (doc/core/SPEC.md §15.34): the names in a file-scope asm's text. An internal function or object of the unit is named by its Rust
   symbol; a word that only looks like one is no name: a mnemonic after a prefix, a type after `@`, a macro's
   argument, a comment's word. Each such word here is an internal function's or object's name too. Its harness walks the section and
   calls the routine. Arbace's own, EPL-1.0. */
/* c2r-mutant: fasm-words */
/* c2r-text: sym */
static __attribute__((used)) int movsb(int v) { return v + 1; }
static __attribute__((used)) int function(int v) { return v * 3; }
static __attribute__((used)) int entry(int v) { return v - 5; }
static __attribute__((used)) int step_table(int v) { return v ^ 9; }
static __attribute__((used)) long weights[3] = { 10, 20, 30 };
static __attribute__((used)) int span_a(int v) { return v; }
int plain(int v) { return v * 100; }

/* a routine: a prefix's mnemonic, a type after @ */
asm("\n"
    "	.pushsection .text.copy_bytes, \"ax\", @progbits	# the unit's own movsb: \"not this one\n"
    "	.globl copy_bytes\n"
    "	.type copy_bytes, @function\n"
    "copy_bytes:\n"
    "	movq %rdx, %rcx /* function, entry; */\n"
    "	rep movsb; ret\n"
    "	.size copy_bytes, . - copy_bytes\n"
    "	.popsection\n");
extern void copy_bytes(void *to, const void *from, unsigned long n);

/* a macro whose argument is another's; the name quoted, the name with an offset, a self-relative one */
asm(".macro one entry:req weight=0\n"
    "	.balign 8\n"
    "	.quad \\entry, \\weight\n"
    ".endm\n"
    ".pushsection step_list, \"aw\"\n"
    "1:	one entry=movsb, weight=weights + 8\n"
    "	one function weights\n"
    "	one entry, weights+16\n"
    "	.quad \"step_table\", weights	# step_table's\n"
    "	.quad plain, 0\n"
    "	step_count = (. - 1b) / 16\n"
    "	.popsection\n"
    "	.purgem one\n");

/* a jump to span_a; and its distance as a number */
asm("	.pushsection .text.tramp, \"ax\", @progbits\n"
    "	.balign 4\n"
    "	.globl tramp\n"
    "	.type tramp, @function\n"
    "tramp:	jmp span_a\n"
    "	.size tramp, . - tramp\n"
    "	.section .rodata\n"
    "	.balign 4\n"
    "	.globl tramp_at\n"
    "tramp_at:\n"
    "	.long span_a - tramp_at\n"
    "	.popsection\n");
extern int tramp(int), tramp_at;

int through(int v) { return tramp(v) == v && (char *)&tramp_at + tramp_at == (char *)span_a; }
void copied(char *to) { copy_bytes(to, "through asm", 12); }
