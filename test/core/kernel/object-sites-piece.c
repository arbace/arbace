/* An assertion over the bytes of a member behind an ordinary function's parameter (doc/core/SPEC.md §15.55, §15.56): nobody says how long the object is, but the member is as long as it is
   declared, and gcc refuses the unit when more letters than that are put into it. Of the object's rest (type 0) nothing is known, so `loose` holds.
   c2r refuses the caller by name. Arbace's own, EPL-1.0. */
/* c2r-refused: an assertion that fails where gcc inlines engrave: the call of too_long */
/* c2r-no-undef: too_long */
/* c2r-mutant: os-piece */
/* c2r-gcc-refuses: declared with attribute error: more letters than the plate has */
typedef __SIZE_TYPE__ size;
struct plate { int depth; char front[6]; char back[10]; int nails; };
int too_long(void) __attribute__((__error__("more letters than the plate has")));
/* N letters put where ROOM bytes are, a number known to be too large refused */
static inline __attribute__((__always_inline__)) int engrave(char *to, size room, size n)
{
	size i;
	if (__builtin_constant_p(room - n) && n > room) return too_long();
	for (i = 0; i < n; i++) to[i] = 'x';
	return (int)n;
}
int loose(struct plate *p) { return engrave(p->front, __builtin_object_size(p->front, 0), 9); }
int fits(struct plate *p) { return engrave(p->front, __builtin_object_size(p->front, 1), 6); }
int spills(struct plate *p) { return engrave(p->front, __builtin_object_size(p->front, 1), 9); }
