/* Without gcc's object of the unit (doc/core/SPEC.md §15.55): where anything in it asks what a compiler may know, each call of a `warning` that stands in the text has a line `read`, whatever its condition is, for an answer may come to every function by a way that no reading of this unit sees. A post office. `clerk` asks whether
   a weight is known and tells the depot, in another unit; `hatch` hears from there whether a parcel is late; `sorter` is called from there, and is handed what they know; `caller` looks where it is called from, which is a constant's question and no number, and its body stands in the text under a name of its own; `lamp` hears nothing from anybody, and the line is there all the same.
   The mutant: nobody is said to ask. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-accepted: caller nobody read - - */
/* c2r-accepted: hatch late read - - */
/* c2r-accepted: lamp dark read - - */
/* c2r-accepted: sorter heavy read - - */
/* c2r-mutant: sites-may-ask */
int depot(int, long);
void late(void) __attribute__((__warning__("the parcel is late")));
void heavy(void) __attribute__((__warning__("the parcel is heavy")));
void nobody(void) __attribute__((__warning__("nobody is at the door")));
void dark(void) __attribute__((__warning__("the lamp is out")));
int clerk(long weight) { return weight == 12 ? depot(__builtin_constant_p(weight), weight) : 0; }
int hatch(void)
{
	if (depot(2, 0) == 7) late();
	return depot(3, 0);
}
int sorter(int sure, long weight)
{
	if (sure) heavy();
	return depot(4, weight);
}
int caller(void)
{
	if (__builtin_return_address(0)) nobody();
	return depot(5, 0);
}
int lamp(int oil) { if (oil < 1) dark(); return depot(6, oil); }
