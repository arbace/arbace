/* The bytes of a member of an element further on behind an inline function's parameter, `p[1].tag` (doc/core/SPEC.md §15.56): what the caller's object has left there, none
   behind a single one, and never more than the member's own. c2r said the member's own size, and the check let the store past the object by (small-c2-1231).
   Judged with object-bytes-index.main.c. Arbace's own. */
/* c2r-same-undef */
/* c2r-mutant: os-index */
#define ALWAYS static inline __attribute__((__always_inline__))
typedef unsigned long size;
struct pair { char tag[6]; short low; int high; };
struct pair one, three[3];
void use(void *);
ALWAYS size next_tag(struct pair *p) { return __builtin_object_size(p[1].tag, 1); }
ALWAYS size next_rest(struct pair *p) { return __builtin_object_size(p[1].tag, 0); }
ALWAYS size first_tag(struct pair *p) { return __builtin_object_size(p[0].tag, 1); }
ALWAYS size next_low(struct pair *p) { return __builtin_object_size(&p[1].low, 1); }
void answers(size *a)
{
	struct pair own;
	use(&own);
	a[0] = next_tag(&one); a[1] = next_rest(&one); a[2] = first_tag(&one); a[3] = next_low(&one);
	a[4] = next_tag(three); a[5] = next_rest(three); a[6] = next_tag(three + 1); a[7] = next_tag(three + 2);
	a[8] = next_tag(&own); a[9] = first_tag(&own); a[10] = next_low(&three[1]); a[11] = next_rest(&three[2]);
}
