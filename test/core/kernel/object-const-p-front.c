/* __builtin_constant_p where gcc's front end must answer, asked of a comma and, at file scope, of a const object (doc/core/SPEC.md §15.3): what keeps a comma is no constant; a comparison of a const object's
   value is one within an initializer, and none in an array's length, a member's or an enumerator, whichever the operator. A bell tower: how often each bell is rung, and which of its numbers are settled
   beforehand. Judged against gcc's object with object-const-p-front.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: const-p-comma */
/* c2r-mutant: const-p-length */
#define SETTLED(x) __builtin_constant_p (x)
static const int strokes = 5;
static const _Bool muffled = 1;
extern int ringers;

/* an initializer: a comma, and the const object compared */
int by_comma[] = { SETTLED ((3, 4)), SETTLED ((3, 4) + 1), SETTLED (!(3, 4)), SETTLED ((3, 4) ? 1 : 2), SETTLED ((int) (3, 4)) };
int not_taken[] = { SETTLED (1 ? 4 : (3, 4)), SETTLED (0 && (3, 4)), SETTLED (sizeof (3, 4)) };
int compared[] = { SETTLED (strokes == 5), SETTLED (!strokes), SETTLED (strokes ? 3 : 4), SETTLED (muffled && 1), SETTLED (strokes) };
/* a length, a member's length, an enumerator */
char treble[SETTLED (strokes == 5) ? 7 : 2] = "t", tenor[SETTLED (!muffled) ? 7 : 2] = "u", bourdon[SETTLED (4 > 3) ? 7 : 2] = "b";
struct frame { char beam[SETTLED (strokes ? 3 : 4) ? 9 : 3], post[SETTLED ((3, 4)) ? 9 : 3]; };
enum { ROUNDS = SETTLED (strokes && 3) ? 60 : 6, CHANGES = SETTLED ((3, 4)) ? 40 : 4, PEALS = SETTLED (0 ? ringers : 3) ? 20 : 2 };
int sizes[] = { sizeof treble, sizeof tenor, sizeof bourdon, sizeof (struct frame), ROUNDS, CHANGES, PEALS };

/* in a function a const object's name is a constant, and a comma none */
int rung (int bell)
{
	static const int settled[] = { SETTLED ((3, 4)), SETTLED (strokes == 5) };
	return settled[bell & 1] * 100 + __builtin_choose_expr (SETTLED ((3, 4) * 0), 20, 10) + __builtin_choose_expr (SETTLED (strokes > 3), 2, 1);
}
