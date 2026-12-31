/* Our own writing: an assertion over a local that was given one of a few constants, which of them is known only when it runs (which of the houses' halls is rented). It holds for
 * each of them, so its call is no code. One that a value breaks: refused-either.
 * nobj-no-undef: wrong
 * nobj-no-undef: roof_too_low
 * nobj-no-undef: ledger_wrong
 * nobj-mutant: may-one
 * nobj-mutant: may-kept
 */
extern void wrong(void) __attribute__((noreturn, error("the wall is over the roof")));
#define ASSERT(x) do { if (!(x)) wrong(); } while (0)
extern int tall;
/* two houses, or three: whichever is picked, its hall fits under the roof */
extern void roof_too_low(void) __attribute__((error("a hall does not fit under the roof")));
extern void ledger_wrong(void) __attribute__((error("the ledger does not match the hall")));

#define GREAT_HALL 0x5200
#define SMALL_HALL 0x3100
#define ROOF 0x6000
#define ATTIC_HALL 0x4400

int halls(int great, int guests)
{
    unsigned long rented = great ? GREAT_HALL : SMALL_HALL;
    unsigned long ledger = rented;

    if (rented < SMALL_HALL)
        ledger_wrong();
    if (ledger > ROOF)
        roof_too_low();

    return (int)(ROOF - ledger) + guests;
}

int halls_wide(int house, int guests)
{
    unsigned long rented = house == 0 ? GREAT_HALL : house == 1 ? SMALL_HALL : ATTIC_HALL;
    unsigned long ledger = rented;

    if (rented < SMALL_HALL)
        ledger_wrong();
    if (ledger > ROOF)
        roof_too_low();

    return (int)(ROOF - ledger) + guests;
}
/* the steps of a stair, given on, reckoned with */
int steps(int k) { int n = tall ? 14 : 9; int m = n * 2 + 1; ASSERT(m <= 29); ASSERT(n != 11); return m * k; }
/* a condition that the two answer differently is asked */
int doors(int k) { int n = tall ? 3 : 8; if (n > 5) k += 100; return k + n; }
/* another value written over it, on every way, on one, in a loop, and read in between */
int again(int k) { int n = tall ? 3 : 4; if (n > 4) wrong(); n = k * 2 + 1; if (n > 4) k += 1000; return k + n; }
int one_way(int k) { int n = tall ? 3 : 4; if (k & 1) n = k * 3; if (n > 4) k += 1000; return k + n; }
int rounds(int k) { int n = tall ? 1 : 2, s = 0; for (int i = 0; i < k; i++) { if (n > 2) s += 100; n = n * 2 + i; } return s + n; }
/* one whose address is told */
void paint(int *);
int told(int k) { int n = tall ? 1 : 2; paint(&n); if (n > 2) k += 1000; return k + n; }
