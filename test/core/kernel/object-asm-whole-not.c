/* What the rule of object-asm-whole.c does not take (doc/core/SPEC.md §15.70): a structure in a general register that gcc takes all the same (the rule asks a union the same questions; none is here). Each has one
   thing about it that no integer of its size stands for here, or another operand whose text names its object, or a second output that may be stored in its place. The C shim's, the
   function or the statement alone. A ferry's cargo. Judged against gcc's object of this file, linked with object-asm-whole-not.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: rorq $16, {o0:r} */
/* c2r-shim: two_bytes type */
/* c2r-text: _sixteen_0(&raw mut */
/* c2r-shim: addressed type */
/* c2r-shim: watched type */
/* c2r-shim: with_truth type */
/* c2r-text: _in_rax_0(&raw mut */
/* c2r-text: _in_low_0(&raw mut */
/* c2r-shim: in_its_own type */
/* c2r-shim: chosen type */
/* c2r-shim: tied type */
/* c2r-text: _twice_0(&raw mut */
/* c2r-text: _part_of_0(&raw mut */
/* c2r-shim: two_decks type */
/* c2r-shim: beside_flag type */
/* c2r-mutant: asm-whole-any */
/* c2r-mutant: asm-whole-twice */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;
struct load { u32 tons; u16 deck, crates; };
struct ticket { u16 deck; };
struct hold { u64 fore, aft; };
struct bill { const u32 *owed; };
struct gauge { volatile u32 depth; u32 at; };
struct hatch { _Bool shut; u32 no; };

/* taken, beside the others: its line of the text is the first above */
void plain(struct load *l) { __asm__("rorq $16, %0" : "+r"(*l) : : "cc"); }

u16 two_bytes(u16 v) { struct ticket t; __asm__("movw %w1, %w0" : "=r"(t) : "r"(v)); return t.deck; }
u64 sixteen(struct hold h) { u64 v; __asm__("movq %1, %0" : "=r"(v) : "r"(h)); return v; }
u32 addressed(const u32 *p) { struct bill b; __asm__("movq %1, %0" : "=r"(b) : "r"(p)); return *b.owed; }
void watched(struct gauge *g) { __asm__("movq $5, %0" : "=r"(*g)); }
u32 with_truth(void) { struct hatch h; __asm__("movabsq $0x700000001, %0" : "=r"(h)); return h.no + h.shut; }
u64 in_rax(struct load l) { u64 v; __asm__("leaq 1(%1), %0" : "=r"(v) : "a"(l)); return v; }
u64 in_low(struct load l) { u64 v; __asm__("leaq 2(%1), %0" : "=r"(v) : "q"(l)); return v; }
u32 in_its_own(void) { register struct load l __asm__("r9"); __asm__("movq $8, %0" : "=r"(l)); return l.tons; }
u64 chosen(struct load *l, int n) { u64 v; __asm__("leaq 3(%1), %0" : "=r"(v) : "r"(n ? l[0] : l[1])); return v; }
u32 tied(u64 v) { struct load l; __asm__("incq %0" : "=r"(l) : "0"(v) : "cc"); return l.tons; }
u32 twice(struct load l) { __asm__("addq %1, %0" : "+&r"(l) : "r"(l) : "cc"); return l.tons; }
u32 part_of(struct load l) { u64 v; __asm__("movq %1, %0\n\taddl %2, %k0" : "=&r"(v) : "r"(l), "m"(l.tons) : "cc"); return v; }
void two_decks(struct load *p, struct load *q) { __asm__("movq $1, %0\n\tmovq $2, %1" : "=&r"(*p), "=&r"(*q)); }
void beside_flag(struct load *p, _Bool *full) { __asm__("addq $1, %0" : "+r"(*p), "=@ccc"(*full)); }
