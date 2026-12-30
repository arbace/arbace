/* A const local whose initializer is a choice under a condition no value of which is known (doc/core/SPEC.md §15.84): the checker tries values of what it reads, and asks the
   class of a part it has no value for once, not at each value: 60 values five deep never ended. Arbace's own, EPL-1.0. */
/* c2r-mutant: classes-again */
/* c2r-mutant-refused: a constant expression of more parts than the checker tries values of */
typedef unsigned char u8; typedef unsigned long u64;
struct reel { u64 wound : 12, slack : 20, thread : 32; u8 knots[24]; };
#define SELDOM(x) __builtin_expect((x) != 0, 0)
#define MOSTLY(x) __builtin_expect((x) != 0, 1)
void wind(struct reel *r, u64 turn) { const u64 by = SELDOM(r->knots[turn & 7] != 3) ? 1U : (-1); r->wound = by; }
int knotted(struct reel *r, u64 turn) { const int way = SELDOM(MOSTLY(r->knots[1] == 9 && !SELDOM(r->knots[2])) || SELDOM(r->knots[turn & 7] > 3)) ? SELDOM(r->knots[3] < turn) ? 6 : 7 : 5; return way; }
int same(struct reel *r, u64 turn) { static const int size = sizeof(struct reel) * 2; const int sure = (r->knots[turn & 7] & 7) < 8; return size + sure; }
