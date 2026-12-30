/* inline's kinds in an object: which definition makes a symbol, and whose body a call and an address reach (doc/core/SPEC.md §15.37). The second unit,
   object-inline.main.c, defines the functions this one defines only inline, each answering otherwise, so a run tells whose was reached.
   Judged against gcc's object of this file: its symbols defined and undefined, and the run. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-mutant: inline-export */
/* c2r-mutant: inline-address */
/* c2r-mutant: inline-unit */
#define GNU_INLINE __attribute__((__gnu_inline__))
#define ALWAYS inline __attribute__((__always_inline__))

/* GNU's extern inline: no symbol; a call takes this body, an address is the other unit's function */
extern inline unsigned long flags_now(void) GNU_INLINE;
extern ALWAYS GNU_INLINE unsigned long flags_now(void)
{
	unsigned long v;
	__asm__ __volatile__("movq $0x5ea, %0\n\taddq $0x5000, %0" : "=rm"(v) : : "cc");
	return v;
}
unsigned long flags_called(void) { return flags_now(); }
unsigned long (*flags_address(void))(void) { return flags_now; }

/* in a table: the address again, a constant */
struct ops { unsigned long (*flags)(void); int (*twice)(int); };
const struct ops table = { flags_now, 0 };

/* C99's inline without extern: no symbol */
inline __attribute__((__always_inline__)) int twice(int a) { return a * 2; }
int twice_called(int a) { return twice(a); }
int (*twice_address(void))(int) { return twice; }

/* never inlined: a call is the other unit's too; but gcc inlines GNU's kind whatever noinline says */
inline __attribute__((__noinline__)) int far_off(int a) { return a + 1; }
int far_called(int a) { return far_off(a); }
extern inline GNU_INLINE __attribute__((__noinline__)) int near_by(int a) { return a + 7; }
int near_called(int a) { return near_by(a); }

/* C99's inline with an extern declaration, GNU's inline without extern, GNU's extern inline that the unit then defines: a symbol each */
inline int emitted(int a) { return a + 3; }
extern int emitted(int a);
inline GNU_INLINE int emitted_gnu(int a) { return a + 4; }
extern inline GNU_INLINE int replaced(int a) { return a + 100; }
int replaced(int a) { return a + 5; }

/* over the unit and its headers: an extern declaration here makes the header's inline definition a symbol; the other has none */
#include "object-inline.h"
extern int by_header(int a);
int again(int a) { return a + 10; }
int header_called(int a) { return header_only(a); }

/* internal, kept: no global symbol */
static inline __attribute__((__used__)) int kept(int a) { return a + 6; }
int kept_called(int a) { return kept(a); }

/* one that the C shim holds (an x87 operand no rule covers): the shim's entry has a name of its own */
extern ALWAYS GNU_INLINE int rounded(double x)
{
	long double y = x;
	int r;
	__asm__("fistpl %0" : "=m"(r) : "t"(y) : "st");
	return r;
}
int rounded_called(double x) { return rounded(x); }

/* the address of the instruction itself (_THIS_IP_'s way): in this function, not in a shim's */
unsigned long here(void) { unsigned long ip; __asm__ __volatile__("lea 0(%%rip), %0" : "=r"(ip)); return ip; }
