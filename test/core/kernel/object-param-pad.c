/* hunt-c2r-0102 (doc/core/SPEC.md §15.45): a parameter by value that is a structure of two scalars with padding, its own address taken. rustc hands the two
   scalars over, and the padding of the parameter held what the frame or a register held: old memory sent on, a comparison of bytes that differs by it, and a
   read of a word over the padding that ends the program. Its padding is zero now from the function's head on.
   Of an inline function gcc 15.2 hands old bytes on itself, so there is none here. Arbace's own. */
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-text: .write_bytes(0, 3) */
/* c2r-mutant: param-pad */
#define APART static __attribute__((noinline))
struct coin { char side; int worth; };
struct bill { long number; short worth; };
struct purse { struct { char lock; } clasp; struct { long held; } in; };
void see(void *p, int n);

APART void coin_sent(struct coin c) { see(&c, sizeof c); }
APART void bill_sent(struct bill b) { b.worth++; see(&b, sizeof b); }
APART void purse_sent(struct purse p) { p.in.held -= p.clasp.lock; see(&p, sizeof p); }
/* every byte compared */
APART int coin_is(struct coin c, struct coin *to) { return __builtin_memcmp(&c, to, sizeof c) == 0; }
/* a word over a scalar and its padding */
APART unsigned coin_word(struct coin c) { return *(unsigned *) &c; }
/* given another value, by its two scalars */
APART void coin_changed(struct coin c, int worth) { if (worth) c = (struct coin){ 't', worth }; see(&c, sizeof c); }
/* the address asked in one arm only */
APART int coin_or(struct coin c, int tell) { if (tell) { struct coin *p = &c; see(p, sizeof *p); return 0; } return c.worth; }
/* no address taken: nothing to write */
APART int coin_sum(struct coin c) { return c.side + c.worth; }

void coins(int side, int worth)
{
	struct coin c = { side, worth };

	coin_sent((struct coin){ side, worth });
	see(&(int){ coin_is((struct coin){ side, worth }, &c) }, sizeof(int));
	see(&(unsigned){ coin_word((struct coin){ side, worth }) }, sizeof(unsigned));
	coin_changed((struct coin){ side, 3 }, worth);
	coin_changed((struct coin){ side, 3 }, 0);
	see(&(int){ coin_or((struct coin){ side, worth }, side > 0) + coin_sum(c) }, sizeof(int));
}

void bills(long number) { bill_sent((struct bill){ number, 20 }); purse_sent((struct purse){ { 2 }, { number } }); }

/* from an object whose padding is zero */
void coins_of(struct coin *c) { coin_sent(*c); see(&(int){ coin_is(*c, c) }, sizeof(int)); }

/* called by C too */
void coin_taken(struct coin c) { see(&c, sizeof c); }
