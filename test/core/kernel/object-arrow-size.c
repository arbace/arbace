/* The bytes behind `p->a->b`, one operation of two steps (doc/core/SPEC.md §15.56): where a is a pointer, b stands in another object than p points
   at, of which only the part's own size is known; where a is an array, in the same one. Before, b's offset was taken off the size of what p points
   at, and a check stopped a program that was right, with nothing said. Judged against gcc's object of this file (object-arrow-size.main.c).
   Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-flags: -fstrict-flex-arrays=3 */
/* c2r-mutant: arrow-once */
#define WHOLE(p) __builtin_dynamic_object_size(p, 0)
#define PART(p) __builtin_dynamic_object_size(p, 1)
typedef unsigned long size;
void stop(size have, size want) __attribute__((__noreturn__));
struct drawer { int papers; char label[40]; long key; };
struct shelf { short width; struct { char tag[6]; }; };
struct desk { struct drawer *across; struct drawer own[2]; char label[12]; struct shelf top[1]; };

/* each checked by the function that writes, for the pointer given to it */
static inline __attribute__((__always_inline__)) int mark(char *const to, char c, size n)
{
	size have = WHOLE(to);
	if (have != (size)-1 && n > have) stop(have, n);
	for (size i = 0; i < n; i++) to[i] = c;
	return n;
}
int across(struct drawer *other, size n) { struct desk d = { other }, *p = &d; return mark(p->across->label, 'a', n); }
int own(size n) { struct desk d = { 0 }, *p = &d; int k = mark(p->own->label, 'o', n); return k * 1000 + d.own[0].label[39] + d.own[1].papers % 7; }
int top(size n) { struct desk d = { 0 }, *p = &d; int k = mark(p->top->tag, 't', n); return k * 1000 + d.top[0].tag[5]; }
/* the answers themselves */
void parts(size *a, struct drawer *other)
{
	struct desk d = { other }, *p = &d;
	a[0] = PART(p->across->label); a[1] = PART(p->own->label); a[2] = PART(p->label); a[3] = PART(p->top->tag);
	a[4] = WHOLE(p->own->label); a[5] = WHOLE(p->label); a[6] = WHOLE(p->top->tag); a[7] = d.own[0].papers;
}
