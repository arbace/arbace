/* Our own writing (label-address-1230): GNU's `&&label` is a place in the code: in an expression, in static objects, a distance, of a label nothing comes to; and a function
 * whose static object has its labels stands apart, though one call alone names it. No `goto *` here.
 * nobj-with: --place
 * nobj-mutant: label-number
 * nobj-mutant: label-first
 * nobj-mutant: label-lost
 * nobj-mutant: label-placed
 * nobj-mutant: peep-label
 * nobj-mutant-arm64: label-number
 * nobj-mutant-arm64: label-first
 * nobj-mutant-arm64: label-lost
 * nobj-mutant-arm64: label-placed
 * nobj-mutant-arm64: peep-label
 */
typedef unsigned long word;
word here(void) { __label__ h; h: return (word)&&h; }
/* a label that nothing jumps to, behind code: its place is there, not the function's beginning */
volatile int log_[4];
word past(int i) { log_[0] = i; log_[1] = i + 1; log_[2] = i * 3; mark: log_[3] = 7; return (word)&&mark; }
/* one label by the code and by a table: K 0 the code's, 1 the table's, 2 a constant table's with bytes added */
word stop(int line, int k)
{
	static void *stops[] = { &&quay, &&mill, &&quay };
	static const struct { short zone; const void *at; char *past; } const_stops[2] = { { 1, &&quay, (char *)&&quay + 3 }, { 2, &&mill, (char *)&&mill + 3 } };
	if (line > 5) goto quay;
	if (line > 3) goto mill;
	if (k == 3) stops[line] = 0;
	if (k == 0) return line == 1 ? (word)&&mill : (word)&&quay;
	return k == 1 ? (word)stops[line] : k == 2 ? (word)const_stops[line].past - 3 : (word)const_stops[line].at + const_stops[line].zone;
quay:	return line * 7;
mill:	return line * 11;
}
volatile int seen; /* (so that no compiler makes one place of two labels) */
long between(int line)
{
	if (line > 5) goto far;
	if (line > 3) goto near;
	return (char *)&&far - (char *)&&near;
far:	seen = 1; return 1;
near:	return seen + 1;
}
/* a label that no way comes to: gcc and we keep an address in the function, clang gives 1; that the object stands at all is what is judged */
word dry(int i)
{
	static const void *const beds[] = { &&bed, &&open };
	if (i > 5) goto open;
	if (0) { bed: return 3; }
	return (word)beds[i];
open:	return 4;
}
/* (its labels are named by its object alone) */
static word landing(int i)
{
	static void *const steps[] = { &&top, &&foot };
	if (i > 8) goto top;
	if (i > 7) goto foot;
	return steps[i & 1] != steps[(i + 1) & 1];
top:	seen = 9; return 50;
foot:	return seen * 20;
}
int lands(int i) { again: if (i > 100) { i -= 100; goto again; } return landing(i) + 1; }
