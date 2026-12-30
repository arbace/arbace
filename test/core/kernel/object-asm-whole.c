/* A structure or a union of 4 or 8 bytes as an operand of an asm statement, whole in one general register (doc/core/SPEC.md §15.70). A beekeeper's rounds: what a statement writes must
   reach every part of the object, and what it reads must be all of its bytes, those that no part has too. What is refused is in object-asm-whole-not.c. Judged against gcc's object of
   this file, linked with object-asm-whole.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: MaybeUninit<u32> */
/* c2r-text: MaybeUninit<u64> */
/* c2r-text: xaddq */
/* c2r-no-text: c2r_asm_ */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-whole-out */
/* c2r-mutant: asm-whole-in */
/* c2r-mutant: asm-whole-before */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

union comb { u32 all; struct { u8 brood, honey, pollen, bare; } of; u16 side[2]; };
struct hive { u32 bees; u16 frames; u8 queen[2]; };
struct swarm { long bees; };
/* (three bytes that no part has) */
struct jar { u8 shade; u32 grams; };
struct tag { u32 row : 6, place : 10, year : 16; };
struct __attribute__((packed)) cart { u8 wheel; struct hive hive; union comb comb; };
enum season { SPRING, AUTUMN };
struct note { enum season when; int degrees; };
union comb last;

/* written alone: read by its parts */
u32 lift(u32 seen)
{
	union comb c;
	__asm__("movl %1, %0\n\tbswapl %0" : "=&r"(c) : "r"(seen));
	return c.of.brood + 3 * c.of.honey + 5 * c.of.pollen + 7 * c.of.bare + c.side[1];
}

/* one long, read and written beside an object in memory: a swarm settles where another hangs; how many hung there */
long settle(struct swarm *branch, struct swarm came)
{
	__asm__ volatile("xaddq %0, %1" : "+r"(came), "+m"(*branch) : : "cc");
	return came.bees;
}

/* read and written behind a pointer */
void turn(struct hive *h, u64 by) { __asm__("addq %1, %0\n\trolq $8, %0" : "+r"(*h) : "r"(by) : "cc"); }

/* read alone, all of it: the bytes between its parts as they were set */
u64 seal(const struct jar *j)
{
	u64 mark;
	__asm__("movq %1, %0\n\tshrq $7, %0\n\txorq %1, %0" : "=&r"(mark) : "r"(*j) : "cc");
	return mark;
}

/* two parameters with parts of a few bits */
u32 renumber(struct tag by, struct tag old)
{
	__asm__("leal (%q0,%q1,4), %k0" : "+r"(old) : "r"(by));
	return old.row + 100 * old.place + 100000 * old.year;
}

/* under their alignment, both ways; an element of a row by its number */
u32 load(struct cart *row, int n, const struct cart *from)
{
	__asm__("rolw $8, %w0" : "+r"(row[n].comb) : : "cc");
	__asm__("movq %1, %0\n\trolq $16, %0" : "=&r"(row[n].hive) : "r"(from[n - 1].hive) : "cc");
	return row[n].comb.all;
}

/* an object of the file; signed parts and an enumeration's */
u32 remark(int degrees)
{
	struct note n = { AUTUMN, degrees };
	__asm__("movl %1, %0" : "=r"(last) : "r"(degrees));
	__asm__("negq %0" : "+r"(n) : : "cc");
	return n.when ^ (u32)n.degrees ^ last.side[0];
}

/* the object in memory is the one in the register: read before the statement, stored after it */
u32 swap_sides(int same, u32 seen)
{
	union comb c = { seen }, spare = { 11 }, *at = same ? &c : &spare;
	__asm__ volatile("incl %1\n\taddl %1, %0" : "+r"(c), "+m"(*at) : : "cc");
	return c.all * 3 + spare.all;
}

/* the same of two pointers: that they are one no text says */
u32 meet(union comb *held, union comb *there)
{
	__asm__ volatile("incl %1\n\taddl %1, %0" : "+r"(*held), "+m"(*there) : : "cc");
	return held->all * 3 + there->all;
}

/* rbx, which rustc keeps, is changed by the text */
u32 split(struct hive h)
{
	__asm__("movq %0, %%rbx\n\tleaq 5(%%rbx,%%rbx,2), %0" : "+r"(h) : : "rbx");
	return h.bees ^ h.frames ^ (u32)h.queen[0] << 8 ^ (u32)h.queen[1] << 16;
}

/* two ways out, the object stored on both */
u32 next_year(struct tag t)
{
	__asm__ goto("addl $0x10000, %0\n\tjc %l[over]" : "+r"(t) : : "cc" : over);
	return t.year + 1000000 * t.row;
over:
	return t.year + 1000000 * t.place;
}
