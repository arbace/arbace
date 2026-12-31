/* What C's checker keeps of a unit under keys of its own, beside its forms' results (c-reds-1230): the operations gcc computes in a
   narrower type, whose operands it then orders otherwise (`pot + fill ()` stored in an int reads pot after the call, in a long before
   it), and a nested constructor of a priority, of which gcc emits nothing. Also a member that declares nothing, and a macro named true.
   Judged by its fragment (bin/core-kernel cstruct-sample). */
#define true 1
struct shelf { int; const long; unsigned short; char jar; };
_Static_assert (sizeof (struct shelf) == true);

static int pot = 1;
static long fill (void) { pot = 40; return 2; }

int stored (void) { int both = pot + fill (); return both; }
long kept_wide (void) { long both = pot + fill (); return both; }
short cast_twice (void) { return (short) (int) (pot + fill ()); }
int chosen (void) { int both = _Generic (pot, int: pot + fill (), default: 0); return both; }

int around (void)
{
  __attribute__ ((constructor (300))) void never (void) { pot = 7; }
  __attribute__ ((constructor)) void always (void) { pot = 3; }
  return pot;
}
