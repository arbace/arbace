/* What c2r refuses by name for aarch64, a function of it beside one it prints (kernel-arm64-c2r-1226, doc/core/SPEC.md §15.69): each is a rule written
   for x86-64 or one no probe has answered yet. The C is good C for the pinned gcc 15.2.0 on an arm64 host (compiled, not run). */
/* c2r-printed: plain vol_read call_not_add seen_now seen_by hide_plain below capped_member capped_wide */
/* c2r-refuses: far_member aligned to 16 by a member's `aligned` or bit-field */
/* c2r-refuses: holds_whole aligned to 16 by a member's `aligned` or bit-field */
/* c2r-refuses: holds_typed aligned to 16 by a member's `aligned` or bit-field */
/* c2r-refuses: tight_far over a packed __int128 */
/* c2r-refuses: call_far aligned to 16 by a member's `aligned` or bit-field */
/* c2r-refuses: part_wide aligned to 16 by a member's `aligned` or bit-field */
/* c2r-refuses: words_of va_arg of words in an object */
/* c2r-refuses: kept_list a va_list stored into an object that holds no VaList */
/* c2r-refuses: back __builtin_return_address of a level that is not the constant 0 */
/* c2r-refuses: frame __builtin_frame_address of a level that is not the constant 0 */
/* c2r-refuses: back_of_any a variadic function: its named arguments leave no two registers */
/* c2r-refuses: when_equal of constraint =@cceq: no rule for it on aarch64 yet */
/* c2r-refuses: in_x19 the register variable x19: no register rustc lets a statement name */
/* c2r-refuses: twice_x3 two operands in x3 */
/* c2r-refuses: in_x27 of the register x27, which rustc allocates */
/* c2r-refuses: moves_pile the global register variable pile in another use than its value read */
/* c2r-refuses: writes_top the stack's own top written */
/* c2r-refuses: changes_x19 the clobber x19 */
/* c2r-refuses: moves_down the text names sp */
/* c2r-refuses: reads_top the text names sp */
/* c2r-refuses: frayed the text names lr */
/* c2r-refuses: cuts_out the text names x29 */
/* c2r-refuses: unpicks the text names x29 */
/* c2r-refuses: drops the text names sp */
/* c2r-refuses: pair_low its type in no one general register */
/* c2r-refuses: at_address %a of the operand (addr */
/* c2r-refuses: far_pair of constraint +Ump */
/* c2r-refuses: next_reg %H of the operand v */
/* c2r-refuses: not_add a parameter, constant only where the function is inlined */
/* c2r-refuses: count_static the clobber x19 */
/* c2r-refuses: tall_read a union's bit-field */
/* c2r-refuses: crc its attribute target("+crc") */
/* c2r-refuses: odd_read a volatile structure moved in pieces under their alignment */
/* c2r-mutant: machine-lacks */
/* c2r-mutant: by-value */
/* c2r-mutant: pack-line */
/* c2r-mutant: asm-dump */
typedef unsigned long u64;
struct far_member { long a __attribute__((aligned(16))); };
struct far_whole { long a, b; } __attribute__((aligned(16)));
struct words { long a, b; };
typedef struct words wide_words __attribute__((aligned(16)));
struct typed { wide_words w; };
struct holder { struct far_whole w; };
struct tight { __int128 v; } __attribute__((packed, aligned(16)));
/* gcc: from x2 on, as its type's alignment says; the Rust type holds bytes alone */
struct part { __int128 v : 100; };

/* 8 bytes under 8, by the field without a name alone; x86-64 has 2 under 2 */
union tall { short s; long : 11; };
struct two_words { long a, b; };
/* #pragma pack caps a member's `aligned` and an __int128's own alignment: from any register, for both */
#pragma pack(8)
struct capped { long a __attribute__((aligned(16))); };
struct capped_wide { __int128 v; };
#pragma pack()
struct odd { char c[6]; };

int tall_read(const union tall *p) { return p->s; }
long plain(long a) { return a + 1; }
long far_member(int k, struct far_member m) { return k + m.a; }
long capped_member(int k, struct capped m) { return k + m.a; }
long capped_wide(int k, struct capped_wide m) { return k + (long)m.v; }
long holds_whole(int k, struct holder m) { return k + m.w.b; }
long holds_typed(int k, struct typed m) { return k + m.w.b; }
long tight_far(int k, struct tight t) { return k + (long)t.v; }
long part_wide(int k, struct part p) { return k + (long)p.v; }
extern long elsewhere(int, struct far_member);
long call_far(long a) { return elsewhere(1, (struct far_member){ a }); }

long words_of(int n, ...) { __builtin_va_list l; __builtin_va_start(l, n); struct words w = __builtin_va_arg(l, struct words); __builtin_va_end(l); return w.a - w.b; }
struct kept { int n; __builtin_va_list l; };
void kept_list(struct kept *k, __builtin_va_list l) { k->l = l; }

void *back(void) { return __builtin_return_address(1); }
void *frame(void) { return __builtin_frame_address(2); }
void *back_of_any(int a, int b, int c, int d, int e, int f, int g, ...) { return __builtin_return_address(0); }

static __attribute__((noinline)) u64 hide_plain(u64 *p, u64 n) { u64 v = *p; asm("add %0, %0, %1" : "+r"(v) : "r"(n)); return v; }
int when_equal(long a, long b) { int r; asm("cmp %1, %2" : "=@cceq"(r) : "r"(a), "r"(b)); return r; }
register long lent asm("x27");
register char *pile asm("sp");
long in_x27(void) { return lent; }
void moves_pile(char *p) { pile = p; }
void writes_top(void) { asm("str wzr, %0" : "=Q"(*(int *)pile)); }
u64 in_x19(u64 v) { register u64 a asm("x19") = v; asm("add x19, x19, #1" : "+r"(a)); return a; }
/* (gcc takes two operands in one register where their values are the same) */
u64 twice_x3(u64 v) { register u64 a asm("x3") = v; u64 r; asm("add %0, %1, %2" : "=r"(r) : "r"(a), "r"(a)); return r; }
u64 changes_x19(u64 v) { asm("mov x19, %0\n\tadd %0, x19, #1" : "+r"(v) :: "x19"); return v; }
void moves_down(void) { asm volatile("sub sp, sp, #32\n\tadd sp, sp, #32"); }
u64 reads_top(void) { u64 v; asm("ldr %0, [sp]" : "=r"(v)); return v; }
u64 below(void) { u64 v; asm("sub %0, sp, #64" : "=r"(v)); return v; }
u64 pair_low(__int128 v) { u64 r; asm("mov %0, %1" : "=r"(r) : "r"(v)); return r; }
u64 at_address(void) { extern long far_place[4]; u64 r; asm("adrp %0, %a1" : "=r"(r) : "S"(&far_place[1])); return r; }
void far_pair(struct two_words *p) { asm("stp xzr, xzr, %0" : "+Ump"(*p)); }
u64 next_reg(u64 v) { u64 r; asm("mov %0, %H1" : "=r"(r) : "r"(v)); return r; }
/* gcc takes the number where it finds one that fits; the parameter is none here */
static inline __attribute__((always_inline)) int not_add(int a) { int r; asm("add %w0, %w1, %w2" : "=r"(r) : "r"(a), "I"(a ? 5 : 5)); return r; }
int call_not_add(int a) { return not_add(a); }
/* one the shim cannot hold whole: it calls a function that is the Rust's alone */
static u64 seen;
static u64 seen_by(const u64 n) { return hide_plain(&seen, n); }
u64 count_static(void) { u64 v; asm("mov x19, #3\n\tmov %0, x19" : "=r"(v) :: "x19"); seen += seen_by(v); return seen; }
u64 seen_now(void) { return seen; }
__attribute__((target("+crc"))) int crc(int a) { return a; }
struct odd odd_read(volatile struct odd *p) { return *p; }
int vol_read(volatile struct odd *o, volatile int *p) { return *p + o->c[1]; }

/* x29 and x30 are taken where each register from x0 on is stored with them (a64-dump.c): not where one is missing, nor in a copy, a load, or a store below the stack
   pointer beside such a cloth. Woven of x0 to x27: a thread of the lower fourteen and one of the upper at each step */
#define WEFT(under, over, at) "stp x" #under ", x" #over ", [%[loom], #" #at "]\n\t"
#define CLOTH WEFT(0, 14, 0) WEFT(1, 15, 16) WEFT(2, 16, 32) WEFT(3, 17, 48) WEFT(4, 18, 64) WEFT(5, 19, 80) WEFT(6, 20, 96) \
  WEFT(7, 21, 112) WEFT(8, 22, 128) WEFT(9, 23, 144) WEFT(10, 24, 160) WEFT(11, 25, 176) WEFT(12, 26, 192) WEFT(13, 27, 208)
#define HEM "stp x29, x28, [%[loom], #232]\n\t"
void frayed(u64 *loom) { asm volatile("str lr, [%[loom], #224]\n\t" CLOTH "nop" : : [loom] "r" (loom) : "memory"); }
u64 cuts_out(u64 *loom) { u64 patch; asm volatile(CLOTH "add %[patch], x29, #0\n\tstr x28, [%[loom], #224]" : [patch] "=&r" (patch), [loom] "+r" (loom) : : "memory"); return patch; }
void unpicks(u64 *loom) { asm volatile(HEM CLOTH "ldr x29, [%[loom], #232]" : : [loom] "r" (loom) : "memory"); }
void drops(u64 *loom) { asm volatile("stur x30, [sp, #-8]\n\t" HEM CLOTH "nop" : : [loom] "r" (loom) : "memory"); }
