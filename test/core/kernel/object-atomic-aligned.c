/* An _Atomic structure, union or complex number of 2, 4, 8 or 16 bytes is aligned to its size, over its members' alignment, so that one instruction may
   move it (doc/core/SPEC.md §15.76): a file's object, an array's elements, a block's static, a local, a parameter; a structure of three bytes
   is not. Moved here by the builtins alone, whose place that is. Judged against gcc's object of this file, linked with
   object-atomic-aligned.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: Align8<Span> */
/* c2r-text: Align4<Dot> */
/* c2r-text: let mut one: c2r_rt::Align8<Span> = c2r_rt::Align8(one); */
/* c2r-mutant: atomic-align */
typedef struct { int from, to; } Span;
typedef struct { short x, y; } Dot;
typedef struct { char r, g, b; } Hue;
typedef union { char byte[8]; int half; } Word;

char before = 1;
_Atomic Span span = { 3, 4 };
char between = 2;
_Atomic Dot dots[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
static _Atomic Hue hue;
_Atomic Word word;
_Atomic _Complex float turn;

unsigned rest(const volatile void *p, unsigned of) { return (unsigned long)p % of; }

unsigned given(_Atomic Span one, char other, _Atomic Dot two) { return rest(&one, 8) * 10 + rest(&two, 4) + other; }

/* what is left of each address: nothing, where the type is one that _Atomic aligns */
unsigned rests(int i)
{
	static char odd;
	static _Atomic Span kept;
	char near[3];
	_Atomic Span here;
	_Atomic Dot small;
	odd += near[0] = i;
	switch (i) {
	case 0: return rest(&span, 8);
	case 1: return rest(&dots[1], 4);
	case 2: return rest(&word, 8);
	case 3: return rest(&turn, 8);
	case 4: return rest(&kept, 8);
	case 5: return rest(&here, 8);
	case 6: return rest(&small, 4);
	}
	return (sizeof hue * 100 + _Alignof(hue)) * 10 + (&odd == 0);
}
/* eight bytes at once */
long moved(long bits) { return __atomic_exchange_n((long *)&span, bits, __ATOMIC_SEQ_CST); }
