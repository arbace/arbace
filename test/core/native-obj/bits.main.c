/* Our own writing: bits.c's other side. The object stands at either end of a page with nothing mapped beside it; each function runs one
 * instruction at a time, and between two of them every plain member's bytes count one up, as another processor's stores would. */
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <sys/mman.h>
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
struct bh { volatile u32 a : 4, b : 3; u8 : 0; u8 f : 8, g : 8; };
struct bi { u32 a : 4, b : 5; u16 : 0; u16 f : 16; };
struct bj { u8 g; struct { u32 a : 4; volatile u32 b : 12; u8 : 0; u8 f : 8; }; u8 h; };
struct bk { u32 a : 4, b : 4; u8 : 0; u8 f : 8; } PK;
static unsigned char *volatile at; static unsigned char mask[64]; static volatile int size; static volatile unsigned steps;
static void step(int s) { steps++; for (int i = 0; i < size; i++) if (mask[i]) at[i]++; }
static void run(const char *name, long (*f)(void *, long), unsigned char *p, long v)
{
	long r; int bad = 0; unsigned char n;
	for (int i = 0; i < size; i++) p[i] = mask[i] ? 0 : (unsigned char)(i * 37 + v);
	at = p; steps = 0;
	__asm__ volatile("pushfq; orl $0x100, (%%rsp); popfq" ::: "memory", "cc");
	r = f(p, v);
	__asm__ volatile("pushfq; andl $~0x100, (%%rsp); popfq" ::: "memory", "cc");
	n = steps;
	for (int i = 0; i < size; i++) if (mask[i] && p[i] != n) bad++;
	printf("%s %ld lost %d stepped %d:", name, r, bad, steps > 2);
	for (int i = 0; i < size; i++) if (!mask[i]) printf(" %02x", p[i]);
	printf("\n");
}
#define D(n) long n##_seta(void *, long), n##_setb(void *, long), n##_geta(void *, long), n##_getb(void *, long), n##_adda(void *, long), n##_incb(void *, long), n##_init(void *, long), n##_void(void *, long);
D(b0) D(b1) D(b2) D(b3) D(b4) D(b5) D(b6) D(b7) D(b8) D(b9) D(ba) D(bb) D(bc) D(bd) D(be) D(bf) D(bg) D(bh) D(bi) D(bj) D(bk)
#define R(n, ...) { struct n x; memset(&x, 0, sizeof x); struct n *q = &x; __VA_ARGS__; size = sizeof x; memcpy(mask, &x, sizeof x); \
	for (int e = 0; e < 2; e++) for (int i = 0; i < 4; i++) { unsigned char *p = e ? page + 4096 - sizeof x : page; long v = vals[i]; \
		run(#n " seta", n##_seta, p, v); run(#n " setb", n##_setb, p, v); run(#n " geta", n##_geta, p, v); run(#n " getb", n##_getb, p, v); \
		run(#n " adda", n##_adda, p, v); run(#n " incb", n##_incb, p, v); run(#n " init", n##_init, p, v); run(#n " void", n##_void, p, v); } }
#define A(m) memset(&q->m, 255, sizeof q->m)
extern struct b7 image[2]; extern struct b9 wide; long of_still(int);
int main(void)
{
	static const long vals[] = { 0, -1, 0x5a5a5a5a5a5a5a5a, 0x123456789abcdef1 };
	unsigned char *page = mmap(0, 3 * 4096, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); page += 4096;
	if (mprotect(page, 4096, PROT_READ | PROT_WRITE)) return 2;
	signal(SIGTRAP, step);
	R(b0, A(f), A(g))
	R(b1, A(f), A(g))
	R(b2, A(f), A(g))
	R(b3, A(f))
	R(b4, A(f), A(g))
	R(b5, A(f))
	R(b6, A(f), A(g))
	R(b7, A(f))
	R(b8, A(f), A(g))
	R(b9, A(f), A(g))
	R(ba, A(f))
	R(bb, A(f), A(g))
	R(bc, A(f))
	R(bd, A(f))
	R(be, A(f), A(g))
	R(bf, A(f), A(g))
	R(bg, A(f), A(g))
	R(bh, q->f = q->g = 255)
	R(bi, q->f = 0xffff)
	R(bj, A(g), A(h), q->f = 255)
	R(bk, q->f = 255)
	for (int i = 0; i < sizeof image; i++) printf("%02x ", ((unsigned char *)image)[i]);
	for (int i = 0; i < sizeof wide; i++) printf("%02x ", ((unsigned char *)&wide)[i]);
	printf("%ld %ld\n", of_still(0), of_still(1));
	return 0;
}
