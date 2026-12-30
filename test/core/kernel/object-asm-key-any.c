/* An inline function that asks whether its number is a constant and only then gives a statement the address the number chooses (doc/core/SPEC.md §15.34, item 8). A call whose number is no
   constant has a copy of its own, in which the question's answer is 0 and what stands behind it is no code; the copies of the calls with a number are as they were. A bakery whose ovens
   count their loaves; the ledger has a row for each statement that names an oven. Arbace's own, EPL-1.0. */
/* c2r-text: fn c2r_key_batch__2( */
/* c2r-text: fn c2r_key_batch__any( */
/* c2r-text: fn c2r_key_bake__any( */
/* c2r-no-text: fn c2r_key_cold__any */
/* c2r-told: ok, whole; 2 calls without a number for an asm's address, of which no object of gcc's says that gcc has none */
/* c2r-told: evening calls batch without a number for its argument 0: where gcc has one, the asm statement behind it and its row are missing here */
/* c2r-mutant: key-any */
/* c2r-mutant: key-any-asked */
/* c2r-mutant: key-any-outside */
/* c2r-also: C2R_LEAVE key-any-silent */
/* c2r-mutant-refused: an asm */
#define inline_ static inline __attribute__((__always_inline__))
struct oven { short heat; int fired; };
struct slip { char oven; short loaves; };
struct oven ovens[5] = { { 0, 0 }, { 180, 0 }, { 210, 0 }, { 0, 4 }, { 240, 0 } };

/* the row: where the statement stands, and which oven's count it steps */
inline_ void stoke(struct oven *const oven) {
	__asm__ volatile("7:	addl $1, %c0(%%rip)\n	.pushsection ledger, \"a\"\n	.balign 4\n8:	.long 7b - 8b, %c0 - 8b\n	.popsection" : : "i"(&oven->fired) : "memory", "cc");
}
inline_ _Bool cold(struct oven *const oven) {
	int heat;
	__asm__("movswl %c1(%%rip), %0" : "=r"(heat) : "i"(&oven->heat) : "memory");
	return heat == 0;
}

/* the statement in an `else`, behind an `&&` and in an arm of `?:`, each with a way beside it that needs no constant: a loaf more is counted, what a cold oven gives costs 1 the loaf, and a
   cold oven has a fee */
inline_ int bake(const unsigned char number, int loaves)
{
	if (!__builtin_constant_p(number))
		ovens[number].fired++;
	else
		stoke(&ovens[number]);
	const int price = (__builtin_constant_p(number) && cold(&ovens[number])) || (!__builtin_constant_p(number) && ovens[number].heat == 0) ? 1 : 3;
	return loaves * price + 20 * (__builtin_constant_p(number) ? cold(&ovens[number]) : ovens[number].heat == 0);
}
/* handed on, and beside a number of its own */
inline_ int batch(int number, int loaves) { return bake(number, loaves) * 100 + bake(4, 1); }

int morning(int loaves) { return batch(2, loaves) + batch(3, loaves); }
/* the ovens of the day's slips, as the shop wrote them */
int evening(const struct slip *slips, int count)
{
	int sum = 0;

	while (count-- > 0)
		sum += batch(slips[count].oven, slips[count].loaves) >> count;
	return sum;
}
/* one that another unit calls has no copies: it is the one for any number */
int ordered(int number, int loaves) { return batch(number, loaves) + bake(1, loaves); }
