/* The ways by which an answer comes to a call (doc/core/SPEC.md §15.55), where gcc's object names each `warning`. A wine merchant's news of a vintage: `cellar` hears it under its other name, `vault`; `carter` as an entry of a list of men, which `send` goes through; `cooper` by an asm statement, which alone says whom `ask_cooper` calls; `press` and `vat` hand it to
   each other until it runs out, and `vat` has the call; `taster` asks for itself, and goes back up to the glass, once it is known. gcc 15.2 makes each call, and no way is followed: whoever has the call has the line, `cork` too, who is told by nobody. The mutant: no line. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-grapevine.o */
/* c2r-accepted: carter spilt told 1 1 */
/* c2r-accepted: cellar corked told 1 1 */
/* c2r-accepted: cooper leaked told 1 1 */
/* c2r-accepted: cork popped told 1 1 */
/* c2r-accepted: taster spat told 1 1 */
/* c2r-accepted: vat sour told 1 1 */
/* c2r-says: ok, told: 6 functions call 6 warning functions gcc kept */
/* c2r-mutant: told-silent */
#define APART __attribute__((__noinline__))
int pour(int, long);
void corked(void) __attribute__((__warning__("the cellar has it")));
void spilt(void) __attribute__((__warning__("the carter has it")));
void leaked(void) __attribute__((__warning__("the cooper has it")));
void sour(void) __attribute__((__warning__("the vat has it")));
void spat(void) __attribute__((__warning__("the taster has it")));
void popped(void) __attribute__((__warning__("the cork has it")));
APART int cellar(int sure, long year) { if (sure) corked(); return pour(1, year); }
int vault(int, long) __attribute__((__alias__("cellar")));
int ask_vault(long year) { return year == 1811 ? vault(__builtin_constant_p(year), year) : 0; }
APART int carter(int sure, long year) { if (sure) spilt(); return pour(2, year); }
typedef int man(int, long);
man *const men[] = { carter, 0 };
int send(int which, long year) { return year == 1811 ? men[which](__builtin_constant_p(year), year) : 0; }
APART int cooper(int sure, long year) { if (sure) leaked(); return pour(6, year); }
int ask_cooper(long year)
{
	man *who;
	__asm__("adrp %0, cooper\n\tadd %0, %0, :lo12:cooper" : "=r" (who));
	return year == 1811 ? who(__builtin_constant_p(year), year) : 0;
}
APART int vat(int sure, long year);
APART int press(int sure, long year) { return year > 3 ? vat(sure, year - 1) : 0; }
APART int vat(int sure, long year) { if (sure) sour(); return year > 2 ? pour(3, year) + press(sure, year - 2) : 0; }
int harvest(long year) { return year == 1811 ? press(__builtin_constant_p(year), year) : 0; }
int taster(long year)
{
	int sure = 0;
	if (year != 1811) return 0;
glass:
	if (sure) spat();
	pour(4, year);
	if (!sure) {
		sure = __builtin_constant_p(year);
		if (sure) goto glass;
	}
	return 1;
}
int cork(int bottles) { if (bottles > 3) popped(); return pour(5, bottles); }
