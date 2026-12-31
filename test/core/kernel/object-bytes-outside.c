/* The bytes of a member of an element past its array, `three[3].tag` of three: the member's own, and none to the element or the object's rest; and those of an array at the
   end of a structure behind an inline function's parameter, `p[1].last`: what the caller's object has left there (doc/core/SPEC.md §15.56, small-c3-0101).
   Judged with object-bytes-outside.main.c. Arbace's own. */
/* c2r-same-undef */
/* c2r-mutant: os-outside */
/* c2r-mutant: os-trail */
#define ALWAYS static inline __attribute__((__always_inline__))
#define SIZE(e, t) __builtin_object_size(e, t)
typedef unsigned long size;
struct pair { char tag[6]; short low; int high; char last[4]; };
struct crate { int n; struct pair two[2]; int end; };
struct pair one, three[3];
struct crate crate;
ALWAYS size last(struct pair *p) { return SIZE(p->last, 1); }
ALWAYS size next_last(struct pair *p) { return SIZE(p[1].last, 1); }
ALWAYS size next_in(struct pair *p) { return SIZE(&p[1].last[1], 1); }
ALWAYS size past(struct crate *p) { return SIZE(p->two[2].tag, 1); }
ALWAYS size past_all(struct crate *p) { return SIZE(p->two[2].tag, 0); }
void answers(size *a)
{
	a[0] = SIZE(three[3].tag, 1); a[1] = SIZE(three[3].tag, 0); a[2] = SIZE(three[3].last, 1); a[3] = SIZE(&three[3], 1);
	a[4] = SIZE(&three[5].high, 1); a[5] = SIZE(&three[4].tag[2], 1); a[6] = SIZE(three[3].tag + 2, 1); a[7] = SIZE(three[3].tag, 3);
	a[8] = SIZE(crate.two[2].tag, 1); a[9] = SIZE(crate.two[1].tag, 1); a[10] = past(&crate); a[11] = past_all(&crate);
	a[12] = last(&one); a[13] = last(three); a[14] = last(three + 2); a[15] = next_last(&one);
	a[16] = next_last(three); a[17] = next_last(three + 2); a[18] = next_in(three); a[19] = next_last(crate.two);
	struct pair *end = &three[3]; char *tag = three[3].tag; a[20] = SIZE(end->tag, 1); a[21] = SIZE(tag, 1);
}
