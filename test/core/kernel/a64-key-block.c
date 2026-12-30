/* A statement that names an object by its symbol, the object declared `extern` in the block that asks (doc/core/SPEC.md §15.34): it is the file's of its name, whole, an
   element or a member of it, the index a number once gcc has inlined. For aarch64; x86-64's is object-asm-key-block.c. Arbace's own, EPL-1.0. */
/* c2r-text: fn c2r_key_lit__row__24( */
/* c2r-text: fn c2r_key_nth__3( */
/* c2r-no-text: c2r_imm_ */
/* c2r-machine: :asm-text */
/* c2r-mutant: key-block */
/* c2r-mutant: asm-key-one */
typedef _Bool bool;
#define inline_ static inline __attribute__((__always_inline__))
struct lamp { int on; int watts; struct { int on; } spare; };
/* whether a lamp is lit; its place is noted first, whoever asks */
inline_ bool lit(int *const lamp) {
  asm goto(".pushsection seen, \"aw\"\n\t.balign 8\n\t.quad %c[lamp]\n\t.popsection\n\tcmp %w[now], %[off]\n\tb.eq %l[dark]"
    : : [lamp] "i" (lamp), [off] "I" (0), [now] "r" (*lamp) : "cc" : dark);
  return 1;
dark:
  return 0; }
int porch_lit(void) { extern struct lamp porch; return lit(&porch.on); }
inline_ bool row_lit(void) { extern struct lamp row[3]; return lit(&row[2].on); }
int rows(void) { extern struct lamp row[]; return row_lit() * 10 + lit(&row[0].on) + lit(&row[1].spare.on) * 100; }
/* the index a parameter of a function gcc inlines, the row declared in there */
inline_ int nth(const int at) { extern struct lamp cellar[4]; return lit(&cellar[at].on) ? cellar[at].watts : 0; }
int cellars(void) { return nth(1) * 100 + nth(3); }
/* the file's own, under the block's name for it: a static, and one a local of its name hides outside */
static struct lamp attic = { 1, 60, { 0 } };
struct lamp hall = { 0, 25, { 1 } };
int attics(void) { extern struct lamp attic; return lit(&attic.on) * attic.watts; }
int halls(int n) { int hall = n; { extern struct lamp hall; n = lit(&hall.on) * 2 + lit(&hall.spare.on); } return n * 10 + hall; }
long *own(void) { static long at[1]; at[0] = (long)&attic; return at; }
