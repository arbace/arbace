/* What the text itself has to show before gcc's object may prove the 1 of a question about a local set once (doc/core/SPEC.md §15.56). A miller has filled a number of sacks, which gcc's optimizer knows, and gcc 15.2's object has in each function a way to its return that passes no call of `load`. That is a proof only where the way
   can come from nothing but the answer: in `plain`, and in `barrier`, whose asm statement stands in no loop. In the others something of the text could end or bend a way too, and the 0 stays: `flood` by what is never reached, `drought` by what is promised, `fire` and `flight` by a call that never comes back, of a function with a body here and of whomever a
   pointer names; `sluice`, `pause`, `wheel` and `echo` by an asm statement or a fence on a cycle: a loop, a jump back, a function that calls itself; `brew` by a call that gcc may leave out; `ledger` by a path that only a number closes, `gossip` by one that another such question closes, `rounds` because its question stands in a loop. `hired` stands in a list that the program may change, so that nobody knows who is called by it, and has its proof; `lodger` is one of two that
   a pointer may name, where gcc may put a copy of its own. A mutant for each condition.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-once-owes.o */
/* c2r-text: dust.wrapping_sub(50) */
/* c2r-text: dust.wrapping_sub(51) */
/* c2r-text: dust.wrapping_sub(52) */
/* c2r-no-text: dust.wrapping_sub(60) */
/* c2r-no-text: dust.wrapping_sub(61) */
/* c2r-no-text: dust.wrapping_sub(62) */
/* c2r-no-text: dust.wrapping_sub(63) */
/* c2r-no-text: dust.wrapping_sub(64) */
/* c2r-no-text: dust.wrapping_sub(65) */
/* c2r-no-text: dust.wrapping_sub(66) */
/* c2r-no-text: dust.wrapping_sub(67) */
/* c2r-no-text: dust.wrapping_sub(68) */
/* c2r-no-text: dust.wrapping_sub(69) */
/* c2r-no-text: dust.wrapping_sub(70) */
/* c2r-no-text: dust.wrapping_sub(71) */
/* c2r-no-text: dust.wrapping_sub(72) */
/* c2r-mutant: sites-once */
/* c2r-mutant: sites-once-unreachable */
/* c2r-mutant: sites-once-returnless */
/* c2r-mutant: sites-once-looped */
/* c2r-mutant: sites-once-fences */
/* c2r-mutant: sites-once-back */
/* c2r-mutant: sites-once-again */
/* c2r-mutant: sites-once-declared */
/* c2r-mutant: sites-once-paths */
/* c2r-mutant: sites-once-others */
/* c2r-mutant: sites-once-loop */
/* c2r-mutant: sites-once-pointed */
#define FILLED(n) __builtin_constant_p(n)
#define NOTHING() __asm__ __volatile__("" : : : "memory")
void load(int);
int grind(int);
char *malt(int) __attribute__((__malloc__));
extern void (*leave)(int) __attribute__((__noreturn__));
static __attribute__((__noreturn__, __noinline__)) void run(int how) { for (;;) grind(how); }
static __attribute__((__noinline__)) int call(int far) { NOTHING(); return far > 0 ? call(far - 2) + grind(far) : 0; }

int plain(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 50; load(sacks); return dust + sacks; }
int barrier(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 51; NOTHING(); load(sacks); return dust + sacks; }
int flood(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 60; if (dust == 90) __builtin_unreachable(); load(sacks); return dust + sacks; }
int drought(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 61; __attribute__((__assume__(dust < 90))); load(sacks); return dust + sacks; }
int fire(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 62; if (dust > 90) run(dust); load(sacks); return dust + sacks; }
int flight(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 63; if (dust > 90) leave(dust); load(sacks); return dust + sacks; }
int sluice(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 64; for (int i = 0; i < dust; i++) NOTHING(); load(sacks); return dust + sacks; }
int pause(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 65; for (int i = 0; i < dust; i++) __atomic_signal_fence(__ATOMIC_SEQ_CST); load(sacks); return dust + sacks; }
static inline void turn(int times)
{
again:
	NOTHING();
	if (--times > 0) goto again;
}
int wheel(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 66; turn(dust); load(sacks); return dust + sacks; }
int echo(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 67; dust += call(dust); load(sacks); return dust + sacks; }
char *brew(int dust, char *cold) { int sacks = 7; if (FILLED(sacks) && dust < 4) return cold + (dust - 68); return malt(sacks); }
int ledger(int dust) { int sacks = 7, debts = 0; if (FILLED(sacks) && dust < 4) return dust - 69; if (debts) return debts; load(sacks); return dust + sacks; }
int gossip(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 70; if (FILLED(dust)) return dust; load(sacks); return dust + sacks; }
int rounds(int dust)
{
	int sacks = 7, day = 0;
	do {
		if (FILLED(sacks) && dust < 4) return dust - 71;
		load(day);
	} while (++day < dust);
	return dust + sacks;
}
int hired(int dust) { int sacks = 7; if (FILLED(sacks) && dust < 4) return dust - 52; load(sacks); return dust + sacks; }
int (*helpers[2])(int) = { hired, grind };
int morning(int dust) { return helpers[dust & 1](dust); }
int lodger(int dust, int bed) { int sacks = 7; if (FILLED(sacks) && bed) return dust - 72; load(sacks); return dust + sacks; }
int shovel(int dust, int bed);
int evening(int dust, int bed) { int (*who)(int, int) = dust > 40 ? lodger : shovel; return who(dust, bed) * 3; }
