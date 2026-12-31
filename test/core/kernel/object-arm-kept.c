/* An answer of __builtin_constant_p kept for a later statement, and the call it would bring the Rust to in an arm of a switch, beside gcc's object that names `aground` nowhere (doc/core/SPEC.md §15.55).
   Where no run comes to the arm, whatever the answer, the function is Rust: `lock`, `quay`, `buoy`, `depth`, `chart`. Where the arm only looks so it stays in C, by the reason that names the call:
   it is run on into (`ebb`), a label in it is jumped to (`tow`), a case stands in a loop around it (`row`), the case is a range's (`reef`), the label is no number of the type before its promotion (`mast`)
   or of the narrower one (`keel`), the number is known to no more than a range (`crew`). A harbour's pilots. Written from that idea alone; judged with object-arm-kept.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w -fno-pie */
/* c2r-gcc-object */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: the call of aground, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-left: ebb tow row reef mast keel crew */
/* c2r-mutant: asks-kept */
/* c2r-mutant: asks-kept-arm */
/* c2r-mutant: sites-arm-fall */
/* c2r-mutant: sites-arm-label */
/* c2r-mutant: sites-arm-within */
/* c2r-mutant: sites-arm-range */
/* c2r-mutant: sites-arm-cut */
/* c2r-mutant: sites-arm-any */
#define KNOWN(x) __builtin_constant_p(x)
void aground(void) __attribute__((__error__("a ship is aground")));
int log_of(int);
/* gcc knows the tide by the line before; the Rust's own answer is 0 */
#define TIDE(n) if ((n) != 4) return -1; int sure = KNOWN(n)
#define PILOT() do { if (!sure) aground(); } while (0)

/* a berth taken in a loop that an answer may leave, as a compare-and-exchange does it */
int lock(long tide, long *berth)
{
	int turns = 0;
	while (1) {
		int far = KNOWN(tide) ? 1 : tide > 3;
		if (far && turns) break;
		switch (sizeof(*berth)) {
		case 4: { log_of(1); break; }
		case 8: { *berth += tide; break; }
		default: aground();
		}
		turns++;
	}
	return turns;
}
int quay(long n)
{
	TIDE(n);
	switch (sizeof(long)) { case 8: return log_of(2); default: PILOT(); }
	return log_of(3);
}
int buoy(long n)
{
	TIDE(n);
	switch (sizeof(long)) { case 1 ... 7: PILOT(); break; case 8 ... 9: return log_of(4); default: PILOT(); }
	return log_of(5);
}
/* -1 is the unsigned number's own case */
int depth(long n)
{
	TIDE(n);
	switch (0xffffffffU) { case -1: return log_of(6); default: PILOT(); }
	return log_of(7);
}
/* 264 cut to a byte before it is promoted */
int chart(long n)
{
	TIDE(n);
	switch ((unsigned char)264) { case 8: return log_of(8); case 264: PILOT(); }
	return log_of(9);
}
int ebb(long n)
{
	TIDE(n);
	switch (sizeof(long)) { case 8: log_of(10); default: PILOT(); }
	return log_of(11);
}
int tow(long n, int rope)
{
	TIDE(n);
	switch (sizeof(long)) { case 8: if (rope) goto drag; return log_of(12); default: log_of(13); drag: PILOT(); }
	return log_of(14);
}
int row(long n, int strokes)
{
	TIDE(n);
	switch (sizeof(long)) { case 4: do { PILOT(); case 8: log_of(15); } while (--strokes > 0); }
	return log_of(16);
}
int reef(long n)
{
	TIDE(n);
	switch (sizeof(long)) { case 5 ... 9: PILOT(); break; default: return log_of(17); }
	return log_of(18);
}
/* 8 is not 264: the label is an int, not a byte */
int mast(long n)
{
	TIDE(n);
	switch ((unsigned char)8) { case 264: return log_of(19); default: PILOT(); }
	return log_of(20);
}
int keel(long n)
{
	TIDE(n);
	switch (0x100000008L) { case 8: return log_of(21); default: PILOT(); }
	return log_of(22);
}
int crew(long n, unsigned hands)
{
	TIDE(n);
	switch (hands & 3) { case 0: return log_of(23); default: PILOT(); }
	return log_of(24);
}
