/* Our own writing (lm-goto-1231): `goto *` away from a table of constants: a table on the stack, a table written while it runs, an address that comes as a parameter, one kept in memory
 * from call to call; loops that the jump leaves and enters; one out of a statement expression; a label that the jump alone comes to; a jump by which two labels are one place.
 * With --known-calls the one caller's constant goes into the drum, whose table and jump stay one.
 * nobj-with: --place --known-calls
 * nobj-regs: loop
 * nobj-regs: body
 * nobj-mutant: label-number
 * nobj-mutant: goto-no-targets
 * nobj-mutant: goto-loop
 * nobj-mutant-arm64: label-number
 * nobj-mutant-arm64: goto-no-targets
 * nobj-mutant-arm64: goto-loop
 */
typedef unsigned long word;
extern int ask(int);
/* the table stands on the stack */
int sorter(int kind, int v)
{
	const void *bins[3] = { &&small, &&middle, &&large };
	int r = v * 3;
	goto *bins[kind];
small:	return r + 1;
middle:	r += ask(v); return r + 2;
large:	return r - ask(r);
}
/* asked with nothing it says where its labels are; asked with one of them it goes there */
word relay(const void *to, word v)
{
	if (!to) return v == 0 ? (word)&&first : v == 1 ? (word)&&second : (word)&&third;
	v ^= 0x55;
	goto *to;
first:	v += 100;
second:	v *= 3;
third:	return v;
}
/* a cook who goes on where they stopped: the place is kept in the pot */
struct pot { const void *at; int i, sum; };
int cook(struct pot *p, int more)
{
	if (p->at) goto *p->at;
	for (p->i = 0; p->i < 4; p->i++) {
		p->sum += more; p->at = &&stirred; return p->sum;
stirred:	p->sum = p->sum * 2 + ask(more); p->at = &&salted; return -p->sum;
salted:		p->sum -= more;
	}
	p->at = &&over;
over:	return 7777;
}
/* loops with values that want registers: the jump leaves the inner and the outer one, goes round, and into the other */
word loops(word n, word mask)
{
	static const void *way[4] = { &&round, &&out, &&off, &&into };
	word a = n, b = mask, c = 1, total = 0, k = 0;
	for (word i = 0; i < n; i++) {
		a = a * 5 + i; b += a >> 3; c ^= b + i;
		for (word j = 0; j < 9; j++) {
			total += a ^ (b + j); c = c * 3 + total;
			goto *way[(total >> 2 & mask) & 3];
round:			b += c & 15; a ^= j;
		}
out:		total += a + b * 2 + c;
	}
	for (; k < 6; k++) {
		total = total * 7 + a + k;
into:		b ^= total; a += b + k; c -= a;
		if ((total & 63) == 5) break;
	}
off:	return total ^ a ^ b << 1 ^ c;
}
/* out of a statement expression's middle, its other operand in hand */
int pick(int i, int v)
{
	static const void *const from[] = { &&left, &&right };
	int r = v + ({ if (i >= 0) goto *from[i & 1]; v * 2; });
	return r;
left:	return v - 1;
right:	return v + 1;
}
/* a constant from its only caller decides one of the labels' code; the table has them all */
static __attribute__((noinline)) int drum(int size, int turns)
{
	static const void *const skins[] = { &&soft, &&hard, &&rim, &&still };
	int beat = 1;
	goto *skins[turns & 3];
soft:	beat += size; if (--turns > 0) goto *skins[turns & 3];
hard:	beat = beat * 2 + (size == 6 ? 1 : ask(beat)); if (--turns > 0) goto *skins[turns % 3];
rim:	beat ^= turns; if (--turns > 0) goto *skins[(turns + beat) & 3];
still:	return beat;
}
int beats(int turns) { return drum(6, turns) - drum(6, turns + 1); }
