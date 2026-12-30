/* GNU C's extended asm statement for aarch64 (kernel-arm64-c2r-1226, doc/core/SPEC.md §15.70): each kind of operand, each modifier, asm goto with
   and without values, a trap with an entry in a section of its own. The C by the pinned gcc 15.2.0 on an arm64 host; the Rust as a text, and its
   statements, written as C again (test/core/kernel/a64_asm.ae), by the same gcc: the same output. Arbace's own. */
/* c2r-mutant: asm-mem */
/* c2r-mutant: asm-width */
/* c2r-mutant: asm-imm */
/* c2r-mutant: asm-imm-any */
/* c2r-mutant: asm-late */
/* c2r-mutant: asm-sym-offset */
/* c2r-mutant: asm-goto-out */
/* c2r-mutant: asm-drop */
/* c2r-mutant: asm-zero */
/* c2r-mutant: machine-lacks */
/* c2r-mutant: asm-noreturn */
/* c2r-mutant: asm-text-names */
/* c2r-mutant: asm-extension */
/* c2r-mutant: asm-fixed */
/* c2r-mutant: asm-clobber */
/* c2r-machine: :asm-text */
/* c2r-plan-mutants: asm-mem asm-width asm-imm asm-imm-any asm-late asm-sym-offset asm-goto-out asm-drop asm-zero asm-fixed asm-clobber */
/* c2r-plan-apart: load_at take step_down */
/* c2r-text: options(nostack, noreturn) */
/* c2r-text: "add {o0:w}, {o1:w}, 5" */
/* c2r-text: "str wzr, [{o0}]" */
/* c2r-text: "cset {o0:w}, eq" */
/* c2r-text: // eleven" */
/* c2r-text: inout("x4") */
/* c2r-text: out("x9") _ */
/* c2r-no-text: att_syntax */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
struct cell { long pad; int n; u8 tag; };

/* a value in a register, by both names */
u32 add_reg(u32 a, u32 b) { u32 r; asm("add %w0, %w1, %w2" : "=r" (r) : "r" (a), "r" (b)); return r; }
u64 add_long(u64 a, u64 b) { u64 r; asm("add %0, %x1, %2" : "=r" (r) : "r" (a), "r" (b)); return r; }
u64 clear_top(u64 a) { asm("mov %w0, %w0" : "+r" (a)); return a; }
/* the immediates: in the text where their letters take them, else in a register */
u32 imm_add(u32 a) { u32 r; asm("add %w0, %w1, %w2" : "=r" (r) : "r" (a), "Ir" (5)); return r; }
u32 imm_add_far(u32 a) { u32 r; asm("add %w0, %w1, %w2" : "=r" (r) : "r" (a), "Ir" (0x12345)); return r; }
u32 imm_add_up(u32 a) { u32 r; asm("add %w0, %w1, %w2" : "=r" (r) : "r" (a), "I" (0x7000)); return r; }
u32 imm_sub(u32 a) { u32 r; asm("add %w0, %w1, %w2" : "=r" (r) : "r" (a), "Jr" (-9)); return r; }
u32 imm_and(u32 a) { u32 r; asm("and %w0, %w1, %w2" : "=r" (r) : "r" (a), "Kr" (0xfffffff0u)); return r; }
u32 imm_and_far(u32 a) { u32 r; asm("and %w0, %w1, %w2" : "=r" (r) : "r" (a), "Kr" (0x12345)); return r; }
u64 imm_or(u64 a) { u64 r; asm("orr %0, %1, %2" : "=r" (r) : "r" (a), "Lr" (0xffff0000ffff0000ul)); return r; }
u64 imm_move(void) { u64 r, s; asm("mov %w0, %2\n\tmov %1, %3" : "=r" (r), "=r" (s) : "M" (0x5a0000), "N" (0x1234000000000000)); return r + s; }
u64 imm_named(void) { u64 r; asm("mov %[to], #%c[n]" : [to] "=r" (r) : [n] "i" (0x77)); return r; }
/* zero: a register's name under %w and %x, a number without */
void store_zero(u32 *p, u64 *q) { asm("str %w2, %0\n\tstr %x3, %1" : "=Q" (*p), "=Q" (*q) : "rZ" (0), "rZ" (0ul)); }
struct two { u32 a, b; };
void store_twice(struct two *p, u32 v) { asm("stp %w1, %w1, %0" : "=Q" (*p) : "rZ" (v)); }
u32 zero_number(u32 a) { asm("add %w0, %w0, #%1" : "+r" (a) : "Z" (0)); return a; }
/* memory by its address */
long load_member(struct cell *c) { long r; asm("ldrsw %0, %1" : "=r" (r) : "Q" (c->n)); return r; }
int load_at(int *p, long i) { int r; asm("ldr %w0, %1" : "=r" (r) : "m" (p[i])); return r; }
static int count = 40;
int count_up(int by) { int t; asm("ldr %w0, %1\n\tadd %w0, %w0, %w2\n\tstr %w0, %1" : "=&r" (t), "+Q" (count) : "r" (by)); return count; }
/* the larger of a cell and a number, stored where no one else wrote between; the cell the first operand, the way back taken by a bit */
int raise_to(int *p, int least) {
  int next, old; u32 lost;
  asm volatile("2:\tldaxr\t%w[old], %[cell]\n\tcmp\t%w[least], %w[old]\n\tcsel\t%w[next], %w[least], %w[old], gt\n\tstxr\t%w[lost], %w[next], %[cell]\n\ttbnz\t%w[lost], #0, 2b"
               : [cell] "+Q" (*p), [lost] "=&r" (lost), [next] "=&r" (next), [old] "=&r" (old) : [least] "r" (least) : "cc");
  return next * 1000 + old;
}
/* a letter of immediates that a number of the running program does not fit */
int less(int v, int by) { int r; asm("sub %w[r], %w[v], %w[by]" : [r] "=r" (r) : [by] "Ir" (by), [v] "r" (v)); return r; }
/* a half word written back with its lowest bit set, what it was in another register */
u16 mark_half(u16 *p) { u16 was; u32 now; asm("ldrh %w1, %0\n orr %w2, %w1, #1\n strh %w2, %0" : "+Q" (*p), "=&r" (was), "=&r" (now)); return was; }
/* ties, narrow values, values through a pointer */
long tied(long a, long b) { long r; asm("sub %0, %0, %2" : "=r" (r) : "0" (a), "r" (b)); return r; }
int tied_narrow(u8 a) { int r; asm("uxtb %w0, %w0\n\tadd %w0, %w0, #1" : "=r" (r) : "0" (a)); return r; }
_Bool same(long a, long b) { _Bool r; asm("cmp %1, %2\n\tcset %w0, eq" : "=r" (r) : "r" (a), "r" (b) : "cc"); return r; }
void through(struct cell *c, u8 v) { asm("mov %w0, #258\n\tadd %w1, %w2, #1" : "=&r" (c->n), "=r" (c->tag) : "r" (v)); }
void *step(void *p) { asm("add %0, %0, #4" : "+r" (p)); return p; }
/* symbols: an object, a place in it, a function of this file, in the text and in a section */
static int table[4] = { 11, 22, 33, 44 };
int by_symbol(void) { int *p; asm("adrp %0, %c1\n\tadd %0, %0, :lo12:%c1" : "=r" (p) : "S" (&table[2])); return *p; }
static int nine(void) { return 9; }
int by_name(void) { int (*f)(void); asm("adr %0, %c1" : "=r" (f) : "i" (nine)); return f(); }
int listed(void) {
  long *p;
  asm("adr %0, 5f\n\t.pushsection .data.own_list, \"aw\"\n\t.balign 8\n5:\t.quad %c1, %c2 - 7\n\t.popsection" : "=r" (p) : "i" (&table[1]), "i" (40));
  return *(int *)p[0] + (int)p[1];
}
/* a parameter that is a constant at every call */
static inline __attribute__((always_inline)) int times(int a, const int n) { int r; asm("add %w0, %w1, %w1, lsl #%c2" : "=r" (r) : "r" (a), "i" (n)); return r; }
int five(int a) { return times(a, 2); }
int nine_times(int a) { return times(a, 3); }
/* what a text says to the compiler alone */
int hidden(int v) { u8 b = v; int w; asm("" : "=r" (w) : "0" (v + 1)); asm("" : "+r" (b)); asm volatile("" :: "r" (&w), "r" (b) : "memory"); asm volatile("" : "+Q" (w)); return w + b; }
void hints(void) { asm volatile("nop\n\tdmb oshld"); asm volatile("hint #0" ::: "memory"); }
/* asm goto: a jump, a label and a symbol as words of a section, values on every way out */
int is_zero(long v) { asm goto("cbz %0, %l[yes]" :: "r" (v) :: yes); return 0; yes: return 1; }
int which(int v) { asm goto("tbnz %w0, #0, %l1\n\ttbnz %w0, #1, %l2" :: "r" (v) :: odd, two); return 0; odd: return 1; two: return 2; }
static struct { int low, high; } bounds = { 21, 34 };
extern struct way { void *to; int *what; int n; } own_ways[];
asm(".pushsection .data.own_ways, \"aw\"\n\t.balign 8\n\t.globl own_ways\nown_ways:\n\t.popsection");
int by_way(int v) {
  asm goto("tbz %w0, #3, %l[near]\n\t.pushsection .data.own_ways, \"aw\"\n\t.quad %l2, %c1\n\t.word 9, 0\n\t.popsection" :: "r" (v), "S" (&bounds.high) :: near);
  return own_ways[0].n;
near:
  return *own_ways[0].what + (own_ways[0].to != 0);
}
int take(int *p, int least) {
  int v;
  asm goto("ldr %w0, %1\n\tcmp %w0, %w2\n\tb.lt %l[low]\n\tadd %w0, %w0, #100" : "=&r" (v) : "Q" (*p), "r" (least) : "cc" : low);
  return v;
low:
  return -v;
}
u8 step_down(u8 v, long *left) { asm goto("subs %1, %1, #1\n\tsub %w0, %w0, #1\n\tb.eq %l4\n\tb.mi %l[under]" : "+r" (v), "+r" (*left) ::: last, under); return v; last: return v + 100; under: return v + 200; }
/* a stop with two numbers in a section, and no way on */
int checked(int v) {
  if (v < 0) { asm volatile(".pushsection .data.own_ends, \"aw\"\n\t.ascii \"end:\"\n\t.hword %c1, %c0\n\t.popsection\n\thlt %1\n\tb ." :: "i" (12), "i" (0x91)); __builtin_unreachable(); }
  return v * 2;
}
/* a flag's register, read by its name */
int flags(long a, long b) { long r; asm("cmp %1, %2\n\tmrs %0, nzcv" : "=r" (r) : "r" (a), "r" (b) : "cc"); return r >> 28; }
/* a name of this file's in the text, and an object whose name is a condition's: the text's word is the condition */
static __attribute__((used, noipa)) int eleven(void) { return 11; }
static int eq = 7;
int by_text(int v) { int (*f)(void); int same; asm("adr %0, eleven // eleven" : "=r" (f)); asm("cmp %w1, #3\n\tcset %w0, eq" : "=r" (same) : "r" (v) : "cc"); return f() * 10 + same + eq; }
/* registers by name: a value in one, a value given and another taken in the same, one the statement spoils while fifteen values are kept */
u64 in_named(u64 v) { register u64 a asm("x4") = v; asm("lsl x4, %0, #2" : "+r" (a)); return a; }
int asks(int what, long with) {
  register int which asm("w0") = what; register long arg asm("x1") = with; register long said asm("x0"); register long more asm("r3");
  asm("madd x3, x0, x1, x1\n\tsub x0, x1, x0" : "=r" (said), "=r" (more) : "r" (which), "r" (arg));
  return said * 1000 + more;
}
#define EACH(m) m(2) m(3) m(4) m(5) m(6) m(7) m(8) m(9) m(10) m(11) m(12) m(13) m(14) m(15) m(16)
static volatile long given;
#define KEEP(n) given = a >> n; long k##n = given;
#define FOLD(n) t = t * 31 + k##n;
long spoils(long a) { EACH(KEEP) long t = 15; asm("mov x9, #-1" ::: "x9"); EACH(FOLD) return t; }
/* the stack pointer read by an instruction: one place, a multiple of 16 */
int stack_read(void) { u64 p, q; asm("mov %0, sp\n\tadd %1, sp, #32" : "=&r" (p), "=r" (q)); return q - p + (p & 15); }
/* memory one of whose letters is `o` */
void store_half(u16 *p, u16 v) { asm volatile("strh %w0, %1" : : "rZ" (v), "Qo" (*p)); }
/* one dialect: braces are characters */
/* a feature's name, which is a register's too */
int with_fp(int v) { asm(".arch_extension fp\n\tadd %w0, %w0, #3" : "+r" (v)); return v; }
int braces(int v) { asm("/* {a|b} */ add %w0, %w0, #1" : "+r" (v)); return v; }
