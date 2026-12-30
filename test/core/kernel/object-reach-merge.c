/* What an item left out still says of a kept one (doc/core/SPEC.md §15.40; arbace.kernel.c2r.reach): a block's function without `extern`,
   whose attributes gcc merges into the one symbol; a struct's member by typeof, which names an anonymous record; a tag declared first in
   a parenthesis that is no parameter list, or after a parameter list of a kept item; a name after an immediate's `$`. Its harness prints
   what the kept ones do. Arbace's own, EPL-1.0. */
/* c2r-reached: 16 */
/* c2r-text: #[unsafe(link_section = ".text.merged")] */
/* c2r-text: struct c2r_tag_wraps__m */
/* c2r-no-text: *mut u8 */
/* c2r-mutant: reach-block-function */
/* c2r-mutant: reach-typeof */
/* c2r-mutant: reach-scope */
/* c2r-mutant: reach-dollar */
int run(int);
static inline int asks(void) { int run(int) __attribute__((noinline, section(".text.merged"))); return run(1); }
int run(int x) { return x + 5; }
/* a variable of the block's: its initializer calls a kept function, and it says nothing of it */
static inline int asks_not(void) { int spare __attribute__((unused)) = run(2); return 3; }
struct { int an; } glob = { 2 };
struct wraps { __typeof__(glob) m; };
int globs(void) { return glob.an; }
/* the tag stands at file scope in sizeof, whatever its brackets */
extern int nobody[sizeof(struct late *)];
static int any(struct late *p) { return p != 0; }
struct late { int v; };
int lates(struct late *p) { return any(p) + p->v; }
/* kept, as it has two declarators: its tag is its parameter list's own; the item after it, left out, declares the file's */
extern int no_one(struct later *p), no_other;
struct holder { struct later *p; };
static int some(struct later *p) { return p != 0; }
struct later { int v; };
int laters(struct later *p) { return some(p) + p->v; }
/* never assembled; the declaration stays, which the count of items says */
int outside(int x);
__asm__(".if 0\n\tmovq $outside, %rax\n.endif\n");
int late_sum(void) { struct late a = { 4 }; struct later b = { 5 }; return lates(&a) * 10 + laters(&b); }
