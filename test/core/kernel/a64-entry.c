/* What c2r writes in module assembly beside a unit's functions, on a machine of one assembler syntax: rustc takes `options(att_syntax)` for x86 alone
   (kernel-arm64-c2r-1226, doc/core/SPEC.md §15.69). Judged as a64-layout.c: the C by the pinned gcc 15.2.0 on an arm64 host, the Rust as a text alone. */
/* c2r-no-text: att_syntax */
/* c2r-text: used: {} */
/* c2r-text: .set also_add, add */
/* c2r-text: ", o0 = inout(reg) */
/* c2r-no-text: "# {o0} */
/* c2r-machine: :asm-syntax */
/* c2r-mutant: asm-empty */
int add(int a, int b) { return a + b; }
extern int also_add(int, int) __attribute__((alias("add")));
int weak_one(void) __attribute__((weak));
int weak_one(void) { return 1; }
static int __attribute__((used)) kept_here(int a) { return a * 3; }
/* a value hidden from the compiler, and a barrier: templates that hold no instruction */
long hide(long v) { asm("" : "+r"(v)); return v; }
int twice(int *p) { int a = *p; asm volatile("" : : : "memory"); return a + *p; }
