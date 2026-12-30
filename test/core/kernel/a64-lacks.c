/* When a missing call proves nothing (doc/core/SPEC.md §15.56, the words `lacks` and `names`): the way of an unknown number calls somebody here whom gcc needn't call, so that he isn't in the object says nothing. A beekeeper's year. `smoke` is the plain case: who hands an unknown number of puffs has `light_smoker` in his code, and `morning` hasn't: `lacks`.
   In `honey` the taster is declared pure and nobody reads what he says, so gcc may leave him out, and the one he asks with him; `harvest` hands two numbers, and its `jar_up` doesn't say for which. In `wax` the comb is weighed inside a question about it, which gcc answers without weighing. `swarm` counts by a function whose type says const, `queen` looks for one that a declaration inside another function
   says is pure, and `sting` calls one that the object knows by another name.
   `feed` asks about the litres first and then about the sugar, and either known number has the feeder hung: in `april` gcc knows the litres by the condition before, which c2r doesn't say, so the `hang_feeder` there isn't the sugar's, and nothing is said of `march`, where the litres are anybody's: c2r can't tell the two apart for certain. In `flood` it is a helper on the way that lets nobody by but eight litres, and in `winter` a roof that is always there, asked as a truth value: gcc knows the first number, and the general way that c2r sees is never gone. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-lacks.o */
/* c2r-proof: morning smoke 1 lacks light_smoker */
/* c2r-proof: harvest honey 1 alike jar_up */
/* c2r-proof: harvest honey 1 alike jar_up */
/* c2r-proof: candle wax 1 copy - */
/* c2r-proof: may swarm 1 copy - */
/* c2r-proof: june queen 1 copy - */
/* c2r-proof: july sting 1 copy - */
/* c2r-proof: april feed 2 alike hang_feeder */
/* c2r-proof: march feed 2 alike hang_feeder */
/* c2r-proof: pour feed 2 alike hang_feeder */
/* c2r-proof: winter wrap 2 copy - */
/* c2r-mutant: ck-others */
/* c2r-mutant: ck-pure */
/* c2r-mutant: ck-idle */
/* c2r-mutant: ck-plain */
#define SURE(x) __builtin_constant_p(x)
int light_smoker(int, int);
int ask_keeper(int, int);
int jar_up(int, int);
int hang_feeder(int, int);
int stir_pot(int, int);
int fetch_wool(int, int);
void spill_over(int) __attribute__((noreturn));
int weigh_comb(int, int);
typedef int count(int, int);
extern const count bees_in;
int find_queen(int, int);
int call_doctor(int, int) __asm__("doctor_called");
static inline int smoke(int hive, int puffs)
{
	int calm = 0;
	if (SURE(puffs)) calm += puffs * 2; else calm += light_smoker(hive, puffs);
	return calm + hive;
}
static __attribute__((pure)) int taste(int hive, int frames) { return ask_keeper(hive, frames) + 1; }
static inline int honey(int hive, int frames)
{
	int jars = 1;
	if (SURE(frames)) jars = jar_up(hive, frames); else taste(hive, frames);
	return jars;
}
static inline int wax(int hive, int frames)
{
	int pounds = 3;
	if (SURE(frames)) pounds += frames; else pounds -= SURE(weigh_comb(hive, frames)) + frames;
	return pounds ^ hive;
}
static inline int swarm(int hive, int boxes)
{
	int left = hive;
	if (SURE(boxes)) left -= boxes; else bees_in(hive, boxes);
	return left;
}
static inline int queen(int hive, int years)
{
	int eggs = 9;
	if (SURE(years)) eggs -= years; else { find_queen(hive, years); eggs = hive; }
	return eggs * hive;
}
static inline int sting(int hive, int bees)
{
	int days = hive & 1;
	if (SURE(bees)) days += bees / 2; else days = call_doctor(hive, bees);
	return days;
}
static inline int feed(int hive, int litres, int sugar)
{
	int days = 2;
	if (SURE(litres) && litres > 4) days += hang_feeder(hive, litres);
	else if (SURE(sugar)) days -= hang_feeder(hive + 1, sugar);
	else days = stir_pot(hive, sugar);
	return days * 3;
}
int april(int hive, int litres) { return litres == 6 ? feed(hive, litres, 2) : ask_keeper(hive, litres); }
int march(int hive, int litres) { return feed(hive, litres, 5); }
static inline void cup(int litres) { if (litres != 8) spill_over(litres); }
static inline int pour(int hive, int litres) { cup(litres); return feed(hive, litres, 3); }
int flood(int hive, int litres) { return pour(hive, litres); }
static inline int wrap(int hive, int roofed, int blankets)
{
	int warm = hive * 2;
	if (SURE(roofed)) warm += roofed; else if (SURE(blankets)) warm -= blankets; else warm = fetch_wool(hive, blankets);
	return warm;
}
int winter(int hive, int roof[static 1]) { return wrap(hive, (_Bool) roof, 2); }
int autumn(int hive, int roofed, int blankets) { return wrap(hive, roofed, blankets); }
int morning(int hive) { return smoke(hive, 6); }
int evening(int hive, int puffs) { return smoke(hive, puffs); }
int harvest(int hive) { return honey(hive, 8) - honey(hive + 1, 10); }
int candle(int hive) { return wax(hive, 4); }
int may(int hive) { return swarm(hive, 2); }
int june(int hive) { return queen(hive, 3); }
int breeder(int hive) { extern int find_queen(int, int) __attribute__((pure)); return find_queen(hive, 1); }
int july(int hive) { return sting(hive, 12); }
int august(int hive, int bees) { return sting(hive, bees); }
