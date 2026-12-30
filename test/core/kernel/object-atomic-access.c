/* What C writes as a plain access of an _Atomic object is one sequentially consistent operation (C23 6.2.6.1, 6.5.17.3; doc/core/SPEC.md §15.77): a load, a
   store, a fetch-and-op for `+= -= &= |= ^= ++ --` of integers and pointers, a compare-exchange loop for any other update, the operand evaluated
   once and before the place. Judged against gcc's object of this file, linked with object-atomic-access.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: AtomicI32::from_ptr(&raw mut stock).fetch_add( */
/* c2r-text: .fetch_byte_sub( */
/* c2r-text: .compare_exchange( */
/* c2r-text: f64::from_bits( */
/* c2r-mutant: atomic-plain */
/* c2r-mutant: post-pre */
/* c2r-mutant: bool-update */
typedef struct { int from, to; } Span;
struct shelf { char row; _Atomic unsigned full; };

extern int ask(int);
_Atomic int stock = 10;
_Atomic short low = 7;
_Atomic unsigned char tag = 250;
_Atomic long big = 1L << 40;
_Atomic _Bool open;
_Atomic double weight = 1.5;
_Atomic float rate = 3;
_Atomic _Complex float turn;
_Atomic Span span = { 3, 4 };
int cells[8];
int *_Atomic at = cells + 2;
static const _Atomic int fixed = 7;
struct shelf shelves[4];
_Atomic int row[6];

int reads(void) { return stock + low + tag + (big >> 38) + open + fixed; }
int assigned(int v) { int kept = low = v; open = v; big = v; return kept + (tag = v); }
int steps(void) { int a = stock++, b = --low, c = tag++, d = big--; return a * 1000 + b * 100 + c * 10 + d; }
int folded(int v) { stock += v; stock -= 3; tag &= 0x1f; big |= v; stock ^= 5; return (low += v) + (tag += 200) + stock + (int)big; }
int looped(int v) { stock *= v; stock /= 3; tag <<= 2; big %= 7; low >>= 1; return (stock *= 2) + (tag -= 1) + (int)big + low; }
int flags(void) { int r = open++; r = r * 10 + open--; open |= 6; r = r * 10 + open; open ^= 1; return r * 10 + (open += 256); }
double floats(double x) { weight += x; rate *= 2; stock += x; weight--; double seen = rate; return weight++ + seen + (rate -= 0.5f); }
long pointers(int n) { at += n; at -= 1; int *was = at++; *was = 5; *++at = 6; return (at - cells) * 10 + (was - cells); }
int whole(Span to) { Span old = span; span = to; Span now; now = span; return old.from * 1000 + old.to * 100 + now.from * 10 + now.to; }
int parts(void) { turn = 3; turn *= 2; turn += 1.0if; _Complex float seen = turn; return (int)__real__ seen * 10 + (int)__imag__ seen; }
unsigned members(struct shelf *p, int i) { p->full += 2; shelves[i].full = 9; shelves[i].full--; shelves[i].full *= p->full; return p->full * 1000 + shelves[i].full; }
/* the operand first, then the place, each once */
int order(void)
{
	row[ask(1)] = ask(2);
	row[ask(3)] += ask(4);
	row[ask(1)] *= ask(5);
	row[ask(2)] = row[ask(5)] = ask(1);
	return row[1] * 1000 + row[3] * 100 + row[2] * 10 + row[5];
}
/* a local, in conditions; reads for nothing */
int local(int n)
{
	_Atomic int left = n;
	int turns = 0;
	while (left) { left--; turns++; }
	for (left = 3; left < 9; left += 2) turns += left;
	stock;
	(void)low;
	return left ? turns : -1;
}
