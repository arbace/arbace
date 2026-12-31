/* `warning`s of which the text of the unit alone says too little (doc/core/SPEC.md §15.55), beside gcc's object. A mill on a brook. `miller` asks the neighbour, in another unit, whether the loft is full, and it is `apprentice` who told them whether a number is known: gcc 15.2 keeps the call, and `miller`, who asks nothing of a compiler, has a line for
   it. `weigh` asks about the sacks that `loft` and `cellar` hand it, and c2r reads that neither brings it to the call of `heaped`; but the object names that one, for `yard`'s sake here, and doesn't say whose call it is: the call stands in `weigh` where C has it, and no trap in its place. `sluice` calls `flooded`, which an asm statement in its own body makes a name of `spill`: gcc's object defines the name and has no relocation for the call, so the line says `-`. `pond` calls `drained`, another name of `spill` by `.weakref`, which leaves no such name in the object at all: what an asm statement spells is no witness, so its line says that the object lacks the name, and so does that of the statement; but gcc made the call, so `pond`, whose answer 0 a local keeps, stays in the Rust. `weir`'s call stands in the object under `brook` too, which an asm statement at file scope puts in its place: `weir`'s line tells of both. The mutants: no line; a trap where a reading alone would leave the call out; a name that is defined counted as one left open; and `brook`
   taken for a function of its own, of which nobody tells; and a name that isn't in the object taken for one that nobody calls, `pond` refused. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-neighbours.o */
/* c2r-accepted: weigh heaped told 0 1 */
/* c2r-accepted: yard heaped told 1 1 */
/* c2r-accepted: miller full told 1 1 */
/* c2r-accepted: - drained unnamed 1 0 */
/* c2r-accepted: pond drained unnamed 1 0 */
/* c2r-accepted: sluice flooded told - - */
/* c2r-accepted: weir low told 1 1 */
/* c2r-says: ok, told: 5 functions call 4 warning functions gcc kept; 2 calls of 1 error or warning function in the text that gcc's object doesn't make by that name */
/* c2r-text: heaped() */
/* c2r-mutant: told-silent */
/* c2r-mutant: told-trapped */
/* c2r-mutant: sites-own-body */
/* c2r-mutant: accepted-dropped */
/* c2r-mutant: accepted-place */
int ring(int);
int neighbour(int, long);
void full(void) __attribute__((__warning__("the loft is full")));
void heaped(void) __attribute__((__warning__("the heap is known")));
void flooded(void) __attribute__((__warning__("the yard is under water")));
void drained(void) __attribute__((__warning__("the pond is empty")));
void low(void) __attribute__((__warning__("the brook is low")));
int apprentice(long sacks) { return sacks == 30 ? neighbour(__builtin_constant_p(sacks), sacks) : 0; }
int miller(long sacks)
{
	if (neighbour(2, sacks)) full();
	return ring(1);
}
static inline __attribute__((__always_inline__)) int weigh(long sacks)
{
	if (__builtin_constant_p(sacks) && sacks < 50) heaped();
	return ring((int)sacks);
}
int loft(long sacks) { return weigh(sacks); }
int cellar(void) { return weigh(80); }
int yard(int spans)
{
	if (spans > 9) heaped();
	return ring(spans);
}
static __attribute__((__noinline__, __used__)) void spill(void) { ring(2); }
int sluice(int gate)
{
	__asm__(".set flooded, spill");
	if (gate == 4 && __builtin_constant_p(gate)) flooded();
	return ring(gate);
}
__asm__(".weakref drained, spill");
int pond(int depth)
{
	int gauged = __builtin_constant_p(depth);
	if (depth == 2 && !gauged) drained();
	return ring(depth + 1);
}
int weir(int water)
{
	if (water < 9) low();
	return ring(water);
}
__asm__(".globl brook\n\t.set brook, weir");
