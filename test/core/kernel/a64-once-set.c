/* A question of __builtin_constant_p about a function's own local that is given a constant once, is never written again and whose address nobody takes (doc/core/SPEC.md §15.56). gcc's optimizer says 1, c2r alone says 0 in ordinary code
   (K3-D27). For such a local the 1 is given only with proof, which is gcc's object; without one the 0 stays (object-const-p-local.c).
   The proof: where the 0 would bring every run of the function to a call of a function the unit only declares, and gcc's object has a way from its entry to a return that passes no such call, the object proves the 1, and c2r is to say it: `evening`, `trim`,
   `bells`, `alone`, whose local is a null pointer, and `watch`, whose two copies both show the way. In all others the answer stays 0: the local is written again or lent, or the way would be there with the 0 too, or may pass the call by a pointer or through another function, or the
   question stands in a loop, or, in `relieve`, one of the two copies shows no way, so that nothing says what gcc answered in it, and c2r's text is one for both. A lighthouse keeper, who is woken or not. The task is this file's own; written from the idea alone. As object-once-set.c;
   a64-once-set.o is gcc 15.2's object of this very text with these options, its sums beside it. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-once-set.o */
/* c2r-text: fog.wrapping_sub(70) */
/* c2r-text: .wrapping_sub(71) */
/* c2r-text: .wrapping_sub(72) */
/* c2r-text: .wrapping_sub(73) */
/* c2r-text: .wrapping_sub(74) */
/* c2r-no-text: fog.wrapping_sub(80) */
/* c2r-no-text: hours.wrapping_sub(81) */
/* c2r-no-text: storm.wrapping_sub(82) */
/* c2r-no-text: fog.wrapping_sub(83) */
/* c2r-no-text: fog.wrapping_sub(84) */
/* c2r-no-text: fog.wrapping_sub(85) */
/* c2r-no-text: fog.wrapping_sub(86) */
/* c2r-no-text: fog.wrapping_sub(87) */
/* c2r-no-text: sum.wrapping_sub(88) */
/* c2r-no-text: .wrapping_sub(89) */
/* c2r-mutant: sites-once-way */
/* c2r-mutant: sites-once-written */
/* c2r-mutant: sites-once-copies */
/* c2r-mutant: sites-once-null */
#define KNOWN(x) __builtin_constant_p(x)
#define ALWAYS static inline __attribute__((__always_inline__))
struct lamp { int worn, oil; };
void wake(int);
void nod(int);
int ask(int);
void lend(int *);
extern void (*whom)(int);

/* the answer 1: calls of `wake`, which the harness counts */
int evening(int fog)
{
	int hours = 9;
	if (KNOWN(hours + 3) && fog < 4) return fog - 70;
	wake(hours);
	return hours + fog;
}
int trim(struct lamp *l)
{
	unsigned wick = 12;
	if (!KNOWN(wick / 4)) l->worn += 5;
	else if (l->worn < 3) return l->oil - 71;
	wake(l->worn);
	l->worn = 0;
	return wick;
}
#define SLEEP_ON(n, calm) do { if (KNOWN(n) && (calm)) { l->oil -= 72; return; } } while (0)
void bells(struct lamp *l, int wind)
{
	long ropes = 2;
	SLEEP_ON(ropes * 8, wind == 0);
	l->worn += wind;
	wake(ropes);
}

/* a pointer to nobody */
int alone(struct lamp *l, int calm)
{
	struct lamp *mate = 0;
	if (KNOWN(!mate) && calm) return l->oil - 74;
	wake(mate ? mate->worn : 3);
	return l->worn + 1;
}

/* one function, put into two, and both copies have the short way */
ALWAYS int watch(struct lamp *l, int calm)
{
	int turns = 6;
	if (KNOWN(turns - 1) && calm) return l->oil - 73;
	wake(turns);
	return l->worn + turns;
}
int midnight(struct lamp *l, int wind) { return 2 * watch(l, wind < 2); }
int dawn(struct lamp *l, int calm) { l->worn++; return watch(l, calm); }

/* the answer 0. Where gcc says 1 all the same the two ways do the same: `nod` isn't counted */
/* written again before the question */
int again(int fog)
{
	int hours = 4;
	fog -= ask(hours) / 2;
	hours = 5;
	if (KNOWN(hours) && fog < 4) return fog - 80;
	nod(hours);
	return fog - (fog < 4 ? 80 : hours);
}
/* written in one branch: gcc says 0 too */
int by_storm(int storm, int calm)
{
	int hours = 4;
	if (storm) hours = ask(storm);
	if (KNOWN(hours) && calm) return hours - 81;
	wake(hours);
	return hours;
}
/* written in one branch, behind the question */
int by_storm_later(int storm, int calm)
{
	int hours = 4;
	if (KNOWN(hours) && calm) return storm - 82;
	nod(hours);
	if (calm) return -82 + storm;
	if (storm) hours = ask(storm);
	return hours;
}
/* its address taken, behind the question */
int lent(int fog)
{
	int hours = 4;
	if (KNOWN(hours) && fog < 4) return fog - 83;
	nod(hours);
	if (fog < 4) return -83 + fog;
	lend(&hours);
	return hours;
}
/* its address taken before it: gcc says 0 too */
int lent_before(int fog)
{
	int hours = 4;
	lend(&hours);
	if (KNOWN(hours) && fog < 4) return fog - 84;
	wake(hours);
	return hours;
}
/* a run may leave before `nod` whatever the answer is */
int leaves(int fog, int ship)
{
	int hours = 4;
	if (ship) return ship;
	if (KNOWN(hours) && fog < 4) return fog - 85;
	nod(hours);
	return fog - (fog < 4 ? 85 : hours);
}
/* a pointer may be `nod` beside the direct call */
int by_hand(int fog)
{
	int hours = 4;
	if (KNOWN(hours) && fog < 4) return fog - 86;
	if (fog > 8) whom(hours); else nod(hours);
	return fog - (fog < 4 ? 86 : hours);
}
/* `rounds` calls `nod` itself */
static __attribute__((__noinline__)) void rounds(int n) { do nod(n); while (--n > 0); }
int by_rounds(int fog)
{
	int hours = 4;
	if (KNOWN(hours) && fog < 4) return fog - 87;
	if (fog > 8) rounds(hours); else nod(hours);
	return fog - (fog < 4 ? 87 : hours);
}
/* the question stands in a loop */
int all_night(const int *logs, int n)
{
	int hours = 4, i = 0, sum = 0;
	do {
		if (KNOWN(hours) && !logs[i]) return sum - 88;
		nod(logs[i]);
		if (!logs[i]) return -88 + sum;
		sum += logs[i] * hours;
	} while (++i < n);
	return sum;
}
/* put into two: in `by_night` it is never calm, and that copy has no short way */
ALWAYS int relieve(struct lamp *l, int calm)
{
	int turns = 6;
	if (KNOWN(turns - 1) && calm) return l->oil - 89;
	nod(turns);
	return calm ? -89 + l->oil : l->worn + turns;
}
int by_day(struct lamp *l, int wind) { return 3 * relieve(l, wind < 2); }
int by_night(struct lamp *l) { l->worn++; return relieve(l, 0); }
