#include <stdio.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef signed char s8;
struct p { u8 a; s8 b; u16 c; short d; u32 e : 5, f : 11; int g : 9; _Bool h; };
int add (int, int), sub (int, int), mul (int, int), sdiv (int, int), srem (int, int), shifts (int, int), bits (int, int), s8s (s8, u8), cmps (int, int), cmpu (u32, u32), flag (int, int);
u32 umul3 (u32), udiv (u32, u32), urem (u32, u32); s8 to8 (int); u16 to16 (int);
void put (struct p *, int), update (int); int get (const struct p *), narrow (const struct p *, int), six (int, int, int, int, int, int), press (int, int, int), elvis (int, int);
extern int count; extern u8 small; extern u16 half;
static const int v[] = { 0, 1, -1, 2, 5, 7, 48, 57, 97, 100, 127, 128, 200, 255, 256, 1000, 32767, 32768, 65535, 65536, 0x12345678, 0x7ffffffe, 0x7fffffff, (int) 0x80000001, -7, -100, -129, (int) 0xdeadbeef };
/* what a function changes of the registers it has to keep */
static int kept (int (*f) (int, int, int), int a, int b, int c)
{
	int r, bad;
	__asm__ volatile ("pushl %%ebp\n movl $0x11, %%ebx\n movl $0x22, %%esi\n movl %3, %%edi\n movl $0x44, %%ebp\n calll *%%edi\n subl $0x11, %%ebx\n subl $0x22, %%esi\n subl $0x44, %%ebp\n orl %%ebx, %%esi\n orl %%ebp, %%esi\n popl %%ebp"
	                  : "=a" (r), "=S" (bad), "+d" (b) : "m" (*&f), "0" (a), "c" (c) : "ebx", "edi", "memory");
	return bad ? -12345 : r;
}
int main (void)
{
	int n = sizeof v / sizeof *v; u32 h = 0; struct p p;
#define H(x) (h = h * 31 + (u32) (x))
#define SHOW(name, x) do { h = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { int a = v[i], b = v[j]; (void) b; H (x); } printf ("%s %x\n", name, h); } while (0)
	SHOW ("add", add (a, b)); SHOW ("sub", sub (a, b)); SHOW ("mul", mul (a, b)); SHOW ("umul3", umul3 (a));
	SHOW ("sdiv", sdiv (a, b)); SHOW ("srem", srem (a, b)); SHOW ("udiv", udiv (a, b)); SHOW ("urem", urem (a, b)); SHOW ("shifts", shifts (a, b)); SHOW ("bits", bits (a, b));
	SHOW ("s8s", s8s (a, b)); SHOW ("to8", to8 (a)); SHOW ("to16", to16 (a)); SHOW ("cmps", cmps (a, b)); SHOW ("cmpu", cmpu (a, b)); SHOW ("flag", flag (a, b));
	SHOW ("put", (put (&p, a), get (&p) + narrow (&p, b))); SHOW ("update", (update (a), count + small + half)); SHOW ("six", six (a, b, 3, 4, 5, a)); SHOW ("press", press (a, b, a ^ 5)); SHOW ("elvis", elvis (a, b));
	printf ("%d %d %d\n", s8s (-3, 250), cmps (3, 4), kept (press, 1, 2, 3) == press (1, 2, 3));
	return 0;
}
