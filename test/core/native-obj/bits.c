/* Our own writing (knative-1226; the fault krev-1226's): an access of a bit-field stays inside its run of bit-fields: the member beside it is
 * another processor's to store meanwhile, and what lies past a packed structure is not its own.
 * nobj-regs: body
 * nobj-mutant: whole-unit
 * nobj-mutant: behind-zero
 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
#define PK __attribute__((__packed__))
struct b0 { u32 a : 5, b : 3; u8 f; u16 g; };
struct b1 { u8 f; u32 a : 8, b : 8; u8 g; };
struct b2 { u64 a : 20, b : 4; u8 f; u32 g; };
struct b3 { u16 f; u32 a : 9, b : 7; };
struct b4 { u64 a : 33, b : 7; u8 f; u16 g; };
struct b5 { u8 f; int a : 23, b : 1; };
struct b6 { u8 f; long a : 40; u8 g; u16 b : 3; } PK;
struct b7 { u8 f[2]; u64 a : 5; long b : 40; } PK;
struct b8 { u16 f; u32 a : 12, b : 20; u16 g; } PK;
struct b9 { u8 f; int a : 3; long b : 60; u8 g; } PK;
struct ba { struct { u32 a : 7, b : 1; }; u8 f; };
struct bb { u8 f; struct { u32 : 3; int a : 11; int b : 10; } PK; u8 g; } PK;
struct bc { u32 a : 1; _Bool b : 1; _Bool f; };
struct bd { u32 a : 12, b : 20; u32 f; };
struct be { volatile u32 a : 3, b : 9; u8 f; u8 g; };
struct bf { u8 f; union { u32 a : 4; u8 b : 7; } PK; u8 g; } PK;
struct bg { u8 f; volatile int a : 24; u8 g; volatile long b : 41; } PK;
/* a `:0` ends the run: f and g, bit-fields too, are memory locations of their own (C11 3.14) */
struct bh { volatile u32 a : 4, b : 3; u8 : 0; u8 f : 8, g : 8; };
struct bi { u32 a : 4, b : 5; u16 : 0; u16 f : 16; };
struct bj { u8 g; struct { u32 a : 4; volatile u32 b : 12; u8 : 0; u8 f : 8; }; u8 h; };
struct bk { u32 a : 4, b : 4; u8 : 0; u8 f : 8; } PK;
#define F(n) long n##_seta(struct n *p, long v) { return p->a = v; } long n##_setb(struct n *p, long v) { return p->b = v; } \
	long n##_geta(struct n *p, long v) { return p->a; } long n##_getb(struct n *p, long v) { return p->b; } \
	long n##_adda(struct n *p, long v) { p->a += v; return p->a; } long n##_incb(struct n *p, long v) { long o = p->b++; return o * 3 + (p->b != 0); } \
	long n##_init(struct n *p, long v) { struct n x = { .a = v, .b = v >> 3 }; p->b = x.b; return x.a; } long n##_void(struct n *p, long v) { p->b = v; p->a = 1; return 0; }
F(b0) F(b1) F(b2) F(b3) F(b4) F(b5) F(b6) F(b7) F(b8) F(b9) F(ba) F(bb) F(bc) F(bd) F(be) F(bf) F(bg) F(bh) F(bi) F(bj) F(bk)
/* images: the last field's unit would reach past the object */
struct b7 image[2] = { { { 1, 2 }, 3, -4 }, { { 5, 6 }, 7, 0x123456789a } }; struct b9 wide = { 1, -2, 0x7654321fedcba98, 9 }; static const struct bg still = { 1, -2, 3, -4 };
long of_still(int i) { return i ? still.b : still.a; }
/* nobj-no-steps: its program steps through a part of itself */
