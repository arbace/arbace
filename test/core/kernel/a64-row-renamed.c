/* A second name that never leaves the compiler. `chimneys` is only declared here; `#pragma redefine_extname flues chimneys` says that what C calls `flues` from there on is `chimneys` to the assembler, and C declares it as an extern array of the same type. The arm for a number known by heart names chimneys[6] in its row, the other arm's row flues[6]. Three callers with three numbers, one copy of sweep, and gcc answers that the number isn't known and takes the other arm. gcc itself writes chimneys+144 into that arm's text: the row in the object is against chimneys+0x90, just what the arm for a known number would have written, and `flues` isn't among the symbols. But it's written by the arm that's taken when the number isn't known, so it proves nothing. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A chimney sweep's round: a chimney gets a cross in chalk by the door. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-renamed.o */
/* c2r-printed: sweep sweep_the_school sweep_the_bakehouse sweep_the_castle */
/* c2r-refuses: (unit) c2r-symbol */
/* c2r-proof: none */
/* c2r-mutant: ck-row-noted */
struct chimney { long bricks; int soot, bends; short storks, cold; int swept; };
struct household { int stoves, cakes, white_curtains; };
extern int brushes, ladder, luck;
int drop_the_ball(int feet);
void call_from_the_roof(const char *what, int chimney, int much, int more);
void sneeze(int chimney, int times);
void round_book(const char *when, int chimney, long bricks, int soot, int bends, int storks, int swept);

/* they stand all over the town, in another unit; the old master says "flues" */
extern struct chimney chimneys[8];
#pragma redefine_extname flues chimneys
extern struct chimney flues[8];
void chimney_by_heart(int n);
void chimney_from_the_round(int n);

static inline int sweep(int n, const struct household *h, int feet)
{
	struct chimney *c = &chimneys[n];
	int sacks = 0;
	if (__builtin_constant_p(n)) {
		/* a cross in chalk by the door: 8 bytes, how far from them the place lies where it was drawn; 8 bytes, the chimney */
		__asm__ volatile("1:\n"
			"	.pushsection .door_chalk, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b - .\n"
			"	.quad %c0\n"
			"	.popsection\n"
			: : "i" (&chimneys[6]));
		chimney_by_heart(n);
	} else {
		__asm__ volatile("1:\n"
			"	.pushsection .door_chalk, \"a\"\n"
			"	.balign 8\n"
			"	.quad 1b - .\n"
			"	.quad %c0\n"
			"	.popsection\n"
			: : "i" (&flues[6]));
		chimney_from_the_round(n);
	}
	round_book("on the roof", n, c->bricks, c->soot, c->bends, c->storks, c->swept);
	while (feet-- > 0) {
		int stuck = drop_the_ball(feet) - c->bends;
		if (stuck > 7) { call_from_the_roof("pull the rope", n, stuck, feet); c->bricks--; sneeze(n, 1); continue; }
		if (c->soot > 90) { call_from_the_roof("shut the door below", n, c->soot, feet); c->soot -= 30; sneeze(n, 3); }
		if (brushes < 1) { call_from_the_roof("the other brush", n, brushes, sacks); brushes += 2; }
		c->soot--;
		sacks++;
	}
	if (c->storks) { call_from_the_roof("not this one before autumn", n, c->storks, sacks); c->swept--; luck++; }
	if (h->white_curtains) { call_from_the_roof("take them down", n, h->white_curtains, c->soot); sneeze(n, 2); }
	if (h->stoves > 3) { call_from_the_roof("which one was that", n, h->stoves, c->bends); c->bends++; }
	if (c->cold > 12) { call_from_the_roof("light some straw", n, c->cold, sacks); c->cold = 0; sneeze(n, 5); }
	if (ladder < c->bricks / 20) { call_from_the_roof("the long ladder", n, ladder, (int)c->bricks); ladder += 6; }
	if (h->cakes > 1) { call_from_the_roof("I'll come down", n, h->cakes, luck); luck += h->cakes; }
	c->swept += sacks > 0;
	round_book("in the kitchen", n, c->bricks, c->soot, c->bends, c->storks, c->swept);
	return sacks;
}
int sweep_the_school(const struct household *h) { return sweep(1, h, drop_the_ball(0)); }
int sweep_the_bakehouse(const struct household *h, int feet) { return sweep(6, h, feet) + luck; }
int sweep_the_castle(const struct household *h, int feet) { return sweep(7, h, feet * 3); }
