/* kernel-bodies-read-1226 (doc/core/SPEC.md §15.68): a whole structure or union read or written through a pointer to volatile: one access of 1, 2, 4 or 8 bytes,
   a page table's entry, whatever its alignment; other sizes by gcc's pieces, upwards. The harness reads the halves of what the unit writes from a signal handler. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: volatile-whole */
/* c2r-mutant: volatile-pad */
/* c2r-text: as *const u64) */
/* c2r-text: as *mut u64, */
/* c2r-text: as *const *mut u8) */
/* the padding's bytes, which no run of this harness sees (mutant volatile-pad) */
/* c2r-text: .write_bytes(0, 2) */
/* c2r-no-text: write_volatile(p, v) */
/* c2r-one-access: get_entry movq */
/* c2r-one-access: put_entry movq */
/* c2r-one-access: get_pair movq */
/* c2r-one-access: put_pair movq */
/* c2r-one-access: get_two movq */
/* c2r-one-access: put_two movq */
/* c2r-one-access: get_word movq */
/* c2r-one-access: put_word movq */
/* (rustc masks the padding in the same instruction: `andq (%rdi), %rax`, one read) */
/* c2r-one-access: get_pad movq|andq */
/* c2r-one-access: put_pad movq */
/* c2r-one-access: get_low movq */
/* c2r-one-access: put_low movq */
/* c2r-one-access: get_hold movq */
/* c2r-one-access: put_hold movq */
/* c2r-one-access: get_bits movl */
/* c2r-one-access: put_bits movl */
/* c2r-one-access: cast_pair movq */
/* the control: two accesses, by the program's own text */
/* c2r-many-access: get_parts */
typedef struct { struct { unsigned long bits; } e; } entry_t;
struct pair { unsigned a, b; } __attribute__((aligned(8)));
struct two { unsigned a, b; };
struct pad { unsigned a; unsigned short b; };
struct low { unsigned a, b; } __attribute__((packed));
struct b7 { unsigned char b[7]; };
struct s6 { unsigned short a, b, c; };
struct i3 { unsigned a, b, c; };
struct p2 { void *a, *b; };
struct l3 { unsigned long a, b, c; };
union word { unsigned long w; struct { unsigned short a, b, c, d; } s; };
struct hold { struct pair *p; };
struct bits { unsigned a : 20, b : 12; };
/* a type's two functions: the whole of it read, the whole of it written, once */
#define WHOLE(T, N) T get_##N(const volatile T *p) { return *p; } void put_##N(volatile T *p, T v) { *p = v; }
WHOLE(entry_t, entry) WHOLE(struct pair, pair) WHOLE(struct hold, hold) WHOLE(struct bits, bits) WHOLE(struct two, two)
WHOLE(struct pad, pad) WHOLE(struct low, low) WHOLE(struct b7, b7) WHOLE(struct s6, s6) WHOLE(struct i3, i3)
WHOLE(struct p2, p2) WHOLE(struct l3, l3) WHOLE(union word, word)
/* the bytes after b go out as zero, as a structure stored plainly has them */
void put_made(volatile struct pad *p, unsigned a) { *p = (struct pad) { a, 2 }; }
unsigned get_parts(volatile struct pair *p) { return p->a ^ p->b; }
/* the qualifier the access's alone, by a cast and by a local */
struct pair cast_pair(struct pair *p) { return *(volatile struct pair *) p; }
extern volatile int stop;
void flip(struct two *p)
{
	static const struct two none = { 0, 0 }, all = { ~0u, ~0u };
	volatile struct two *seen = p;
	for (int i = 0; !stop; i++) *seen = i & 1 ? all : none;
}
