/* A statement expression with a label of its own that stands inside a block, an if's, an else's, two deep, jumped to from beside it (doc/core/SPEC.md
   §15.75): the block is brought out, the jump leaves a labelled block. No dispatch loop reaches a statement expression: refused before. The task is this
   file's own, the counting of a purse: coins are rolled, weighed, sorted into heaps, and a bent or an odd one goes on in the middle of a block. Judged
   against gcc's object of this file, linked with object-goto-into.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: 'go_bent: { */
/* c2r-no-text: loop { */
/* c2r-mutant: label-into */
extern int piles[5], looks;
int weigh(int coins);

/* the coins of a pile and its rolls: a block that no condition enters, only a jump, from before the scales or from behind them */
#define COUNT(PILE, ROLLS) ({ \
	__label__ bent; \
	int coins = (PILE); \
	(ROLLS) = 1; \
	if (coins & 1) goto bent; \
	coins = weigh(coins); \
	(ROLLS) += coins / 8; \
	if ((ROLLS) == 4) goto bent; \
	coins += 6; \
	if (0) { bent: coins -= (ROLLS) * 2; (ROLLS) += 20; } \
	coins; })

int purse(int i) { int rolls; return COUNT(piles[i], rolls) * 100 + rolls; }
/* twice in one function, the second out of the expression to the function's own label too */
int two_purses(int i, int j)
{
	int left, right, sum = COUNT(piles[i], left);
	if (sum > 60) return sum - left;
	sum += ({ int more = COUNT(piles[j], right); if (left == right) goto even; more * 3; });
	return sum * 10 + right;
even:
	return -left;
}
/* into the then of an if that also runs by its own condition, past a declaration, and its else */
int roll_up(int i)
{
	return 3 + ({
		__label__ torn;
		int paper = 2;
		if (piles[i] > 70) goto torn;
		paper = weigh(piles[i]) % 11;
		if (paper > 4) { int strip = paper * 2; piles[i] -= strip; torn: paper += 30; looks++; } else piles[i] += 6;
		paper;
	});
}
/* into the else, and two blocks deep */
int heaps(int i)
{
	return ({
		__label__ in;
		int heap = 6;
		if (i > 2) goto in;
		if (piles[i] % 3 == 0) heap = piles[i] / 3; else { heap -= i; { looks += 100; in: heap *= 4; } heap++; }
		heap;
	});
}
#ifdef __x86_64__
/* from an asm goto with an output, into a block that its own condition enters too */
int trebled(const int *pile)
{
	int all;
	return ({
		__label__ odd;
		int side = 5;
		asm goto("imull $3, %1, %0\n\ttestl $1, %0\n\tjnz %l2" : "=r" (all) : "m" (*pile) : "cc" : odd);
		side = all / 2;
		if (side > 40) { odd: side += *pile; }
		side;
	});
}
/* into a block that nothing else enters, where what the statement gave is read */
int topped(const int *pile)
{
	int all;
	return ({
		__label__ odd;
		int heap = 4;
		asm goto("movl %1, %0\n\taddl $9, %0\n\ttestl $2, %0\n\tjnz %l2" : "=r" (all) : "m" (*pile) : "cc" : odd);
		heap += all;
		if (0) { odd: heap = all * 5; }
		heap;
	});
}
#else
int topped(const int *pile) { int all = *pile + 9; return all & 2 ? all * 5 : all + 4; }
int trebled(const int *pile) { int all = *pile * 3, side = all & 1 ? 5 : all / 2; return all & 1 || side > 40 ? side + *pile : side; }
#endif
