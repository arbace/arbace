/* the value a `+` output of an asm statement has before it is read after the inputs, whose effects may be on it, as gcc 15.2 reads it
   (doc/core/SPEC.md §15.32): of an object a called function writes, of a local a statement expression writes, through a pointer, of two
   outputs, of one in a register of its own; the output's place is still found before the inputs.
   Judged against gcc's object of this file, linked with object-asm-plus-last.main.c. Arbace's own, EPL-1.0. */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-plus-first */
int total;
static int step(void)
{
	total = 40;
	return 2;
}

int called(void)
{
	total = 1;
	__asm__ volatile("addl %1, %0" : "+r"(total) : "r"(step()));
	return total;
}

int block(int x)
{
	__asm__ volatile("addl %1, %0" : "+r"(x) : "r"(({ x = 50; 2; })));
	return x;
}

int through(int *p)
{
	*p = 1;
	__asm__ volatile("addl %1, %0" : "+r"(*p) : "r"(({ *p = 60; 2; })));
	return *p;
}

int pair(int a, int b)
{
	__asm__ volatile("addl %2, %0; subl %2, %1" : "+r"(a), "+a"(b) : "r"(({ a *= 3; b *= 5; 2; })));
	return a * 100 + b;
}

int placed(int *a, int i)
{
	int *q = a;
	__asm__ volatile("addl %1, %0" : "+r"(a[total & 1]) : "r"((total++, i)));
	return q[0] * 10 + q[1];
}
