/* Our own writing (expect-1228): __builtin_expect's second operand has an effect. gcc drops it where its fold makes a constant of the first, the address of
 * an object in static storage among them, and keeps it where the first stays the running program's: the address of an automatic object, and any
 * expression two values of what it reads give two answers. A bettor calls the odds before the race: each function says who won, the other side how many
 * calls were made. (The dropped ones are asked in test/c/run/builtin-operands.c: clang, arm64's other side, keeps them.)
 * nobj-mutant: expect-fold
 * nobj-mutant: expect-answers
 */
struct horse { int legs, wins; struct horse *next; };
int calls(int);
#define BET(first) __builtin_expect((long) (first), calls(1))
#define RACE(name, first) long name(int pace, unsigned rain, struct horse *h, int *track) { int turf = pace; struct horse foal = { pace, 3, h }; (void) turf; (void) foal; (void) rain; (void) track; (void) h; return (first); }
/* an automatic object's address: the call is made; the address itself is not printed */
RACE(on_turf, BET(&turf) != 0)
RACE(on_foal, BET(&foal.wins) != 0)
RACE(on_next, BET((char *) &foal + 4) != 0)
long climbs(int pace) { int hill[3] = { pace }; long n = pace; long there = __builtin_expect((long) &hill[1], n += 5); return n * 2 + (there != 0) + hill[0]; }
/* two answers */
RACE(doubled, BET(pace * 2 == 6))
RACE(ridden, BET(h != 0))
RACE(after, BET(pace + 1 == 4))
RACE(wet, BET((rain & 6) == 4))
RACE(won, BET(h && h->wins * 3 > 8))
RACE(level, BET(track[1] - pace < 7))
RACE(shod, BET(h->legs == 4 ? h->wins : 9))
RACE(either, BET(pace == 3 || track[0] == 12))
