/* One statement a function, on bits and on wide numbers (doc/core/SPEC.md §15.32): operands by number and by name, one tied to another, one read and
   written, a flag as the answer, immediates made by C, the names of registers narrower and wider than their objects.
   Judged against gcc's object of this file, linked with object-asm-bits.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: bsrq */
/* c2r-text: =>  */
/* c2r-no-text: c2r_asm_ */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-width */
/* c2r-mutant: asm-imm */

/* the word is picked in C; of a bit's number in a register btq itself takes the last six bits */
_Bool bit(long nr, const unsigned long *p)
{
	_Bool set;
	__asm__("btq %2, %1" : "=@ccc"(set) : "r"(p[nr >> 6]), "r"(nr));
	return set;
}

_Bool bit_nine(const unsigned long *p)
{
	_Bool set;
	__asm__("testl %[nine], %[low]" : "=@ccnz"(set) : [low] "m"(*(const unsigned *)p), [nine] "i"((1 << 10) >> 1));
	return set;
}

unsigned long first_set(unsigned long x)
{
	__asm__("bsfq %0, %0" : "+r"(x) : : "cc");
	return x;
}

/* n is an int, named as a register's 64 bits; bsrq has no answer for 0, so it isn't asked */
int last_set(unsigned long x)
{
	int n;
	if (!x)
		return -1;
	__asm__("bsrq %[x], %q[n]" : [n] "=r"(n) : [x] "r"(x) : "cc");
	return n;
}

/* the bytes of each half, the halves, the bytes of each half again */
unsigned swap32(unsigned x)
{
	__asm__("rolw $8, %w0\n\troll %1, %0\n\trolw $8, %w0" : "+r"(x) : "i"(4 * 4) : "cc");
	return x;
}

unsigned long multiply(unsigned long a, unsigned long b, unsigned long *high)
{
	unsigned long low;
	__asm__("mulq %[b]" : "=a"(low), "=d"(*high) : "0"(a), [b] "r"(b) : "cc");
	return low;
}

unsigned long divide(unsigned long low, unsigned long high, unsigned long by, unsigned long *rest)
{
	__asm__("divq %2" : "+a"(low), "=d"(*rest) : "r"(by), "1"(high) : "cc");
	return low;
}

/* a purse after a payment, and in LOANS one less each time there was not enough in it: a number that the second instruction alone writes */
unsigned pay(unsigned purse, unsigned price, int *loans)
{
	int count = *loans;
	__asm__("subl %[price], %[purse]\n\tsbbl $0, %[count]" : [purse] "+r"(purse), [count] "+r"(count) : [price] "r"(price) : "cc");
	*loans = count;
	return purse;
}

/* what one of N costs: 8, and only 3 below a lot */
unsigned long each(unsigned long n, unsigned long lot)
{
	unsigned long cost;
	__asm__("cmpq %[lot], %[n]\n\tsetae %b0\n\tmovzbl %b0, %k0\n\tleaq 3(%0,%0,4), %0"
		: "=&q"(cost) : [n] "r"(n), [lot] "r"(lot) : "cc");
	return cost;
}
