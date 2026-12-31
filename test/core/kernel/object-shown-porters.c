/* A call through a pointer goes to more than one function (doc/core/SPEC.md §15.55): `quay` hands a load and a rope to one of two porters. `left` looks at the rope, which is anybody's: nobody knows how long it is, and his call goes. `right` looks at the load. On every day but one that never comes it is `right` who is on duty, and the load is a crate of two planks:
   gcc 15.2 knows both and keeps his call, while c2r knows neither, takes the call for either porter's, and its rules for sizes say the unknown; so both refuse the unit.
   The mutant keeps one reading for both porters, for the call that leads to them is one: it finds no size in it that `right` asked, and leaves his call out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: right: an assertion c2r cannot decide: the call of short_load under a condition that asks an object's size */
/* c2r-printed: left quay night */
/* c2r-gcc-refuses: call to 'short_load' declared with attribute error */
/* c2r-mutant: ways-call */
void short_rope(void) __attribute__((__error__("no rope is that short")));
void short_load(void) __attribute__((__error__("too short to carry")));
int carry(void *);
struct crate { long planks[2]; };
static int left(void *load, void *rope)
{
	if (__builtin_object_size(rope, 0) < 24) short_rope();
	return carry(load) + carry(rope);
}
static int right(void *load, void *rope)
{
	if (__builtin_object_size(load, 0) < 24) short_load();
	return carry(rope) - carry(load);
}
int quay(void *anybodys, int days, void *rope)
{
	int (*porter)(void *, void *) = left;
	struct crate own = { { 1, 2 } };
	void *load = anybodys;
	days |= 1;
	if (days) { load = &own; porter = right; }
	return porter(load, rope);
}
int night(void *load, void *rope, int late) { return late ? left(load, rope) : 0; }
