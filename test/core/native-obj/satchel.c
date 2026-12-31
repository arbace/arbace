/* Our own writing: a structure or a union of 4 or 8 bytes as an asm statement's operand, whole in one register (SPEC §15.70): a purse paid into
 * a till, and what the till held handed back. What is refused of them is refused-satchel's.
 * nobj-regs: loop
 * nobj-regs: body
 * nobj-mutant: asm-half
 */
typedef unsigned int u32; typedef unsigned long u64;
#define inl static inline __attribute__((__always_inline__))
struct satchel { u32 letters; unsigned short maps; unsigned char pens[2]; };
union purse { u32 all; struct { unsigned char coins, notes, keys, bare; } in; };
/* what the till held, for what is paid in */
struct pouch {
    unsigned long coins;
};

unsigned long till = 1000;

inl struct pouch purse(struct pouch carried)
{
    __asm__ volatile("lock; xaddq %0, %1"
                     : "+r" (carried), "+m" (till)
                     :
                     : "memory", "cc");
    return carried;
}
u64 paid(u64 coins) { struct pouch back = purse((struct pouch){ coins }); return back.coins * 3 + purse(back).coins; }
/* read alone, all its parts; written alone */
u64 weigh(const struct satchel *s) { u64 w; asm("movq %1, %0; rolq $9, %0" : "=&r"(w) : "r"(*s) : "cc"); return w; }
u32 fill(u32 seen) { union purse p; asm("movl %1, %0; bswapl %0" : "=&r"(p) : "r"(seen)); return p.in.coins + 3 * p.in.notes + 5 * p.in.keys + 7 * p.in.bare; }
/* behind a pointer, in a row by its number, whose reckoning is done once; two results of one statement */
void turn(struct satchel *row, int *n, u64 by) { asm("addq %1, %0; rolq $8, %0" : "+r"(row[(*n)++]) : "r"(by) : "cc"); }
u64 both(struct satchel s, u64 k) { u64 r; asm("movq %0, %1; addq %2, %1; notq %0" : "+r"(s), "=&r"(r) : "r"(k) : "cc"); return r ^ s.letters ^ (u64)s.maps << 20 ^ (u64)s.pens[0] << 40 ^ (u64)s.pens[1] << 50; }
/* two ways out, stored on both */
u32 leave(union purse p) { asm goto("addl $0x10000000, %0; jc %l[full]" : "+r"(p) : : "cc" : full); return p.in.bare; full: return p.all + 1000; }
/* a global one */
union purse mine;
void keep(u32 k) { asm("leal 5(%q1,%q1), %k0" : "=r"(mine) : "r"(k)); }
