/* The bytes of an object whose structure ends in an array with no bound (doc/core/SPEC.md §15.56): the structure's, or as far as the initializer's elements go;
   gcc 15.2 knows both of an object the unit defines, by its name, a member, a pointer of one write. An extern one's elements are another unit's to give:
   nothing is said. The check beside each write stops the program at the first byte too many, as gcc's object does; c2r took each size for unknown and
   left the check out without a word. Judged with object-bytes-open.main.c. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-flags: -fstrict-flex-arrays=3 */
/* c2r-mutant: os-flexible */
#define ALWAYS static inline __attribute__((__always_inline__))
#define WHOLE(p) __builtin_dynamic_object_size(p, 0)
#define PART(p) __builtin_object_size(p, 1)
typedef unsigned long size;
void stop(size have, size want) __attribute__((__noreturn__, __cold__));
struct open { int h; char b[4]; char f[]; };
struct tail { int h; char c; char f[]; };			/* its array begins inside the padding */
struct holds { int a; struct open in; };
struct amid { int a; struct open in; char z[4]; };
struct open global, many[3];
static struct open own;
extern struct open other;
extern struct open late;
struct open late;
struct tail padded;
struct open given = { 1, "abc", "hello" };
static struct open few = { .f = { 1, 2, 3 }, .h = 4 };
struct tail apart = { 1, 2, { [6] = 1 } };
/* an unnamed bit-field takes no value of the list, and a designator goes past it */
struct spaced { unsigned : 5; int c; unsigned : 0; char d; unsigned : 3; unsigned : 2; char f[]; } spaced = { 5, 6, { 1, 2, 3, 4, 5 } };
struct spaced named = { .d = 1, { 1, 2, 3 }, .c = 2 };
struct holds holder;
struct amid middle;

ALWAYS void clear(void *p, size n, const size have) { if (n > have) stop(have, n); __builtin_memset(p, 0, n); }
#define CLEAR(p, n) clear(p, n, WHOLE(p))
#define CLEAR_PART(p, n) clear(p, n, PART(p))
int clear_global(size n) { CLEAR(&global, n); return global.h; }
int clear_part(size n) { global.b[3] = 7; CLEAR_PART(global.b, n); return global.b[3]; }
int clear_own(size n) { CLEAR(&own, n); return own.h + own.b[1]; }
int clear_late(size n) { CLEAR(&late, n); return late.h; }
int clear_local(size n) { struct open v = { 3, "abc" }; CLEAR(&v, n); return v.h + v.b[3]; }
int clear_static(size n) { static struct open v; v.h = 5; CLEAR(&v, n); return v.h; }
int clear_named(size n) { struct open *p = &global; p->h = 6; CLEAR(p, n); return p->h; }
int clear_other(size n) { CLEAR(&other, n); return other.h; }
int clear_padded(size n) { padded.c = 9; CLEAR(padded.f, n); return padded.c; }
int clear_in(size n) { holder.a = 11; CLEAR(&holder.in, n); return holder.a; }
int clear_middle(size n) { middle.z[0] = 4; CLEAR_PART(&middle.in, n); return middle.z[0]; }
int clear_last(size n) { CLEAR(&many[2], n); return many[2].h; }
int clear_given(size n) { CLEAR(&given, n); return given.h + given.f[5]; }
int clear_few(size n) { CLEAR(few.f, n); return few.h + few.f[2]; }
int clear_apart(size n) { CLEAR(apart.f, n); return apart.h + apart.f[6]; }
int clear_spaced(size n) { CLEAR(spaced.f, n); return spaced.c + spaced.f[4]; }
int clear_designated(size n) { CLEAR(named.f, n); return named.c + named.f[2]; }
void answers(size *a)
{
	a[0] = WHOLE(&global); a[1] = WHOLE(global.f); a[2] = PART(&global.h); a[3] = WHOLE(&many[1]); a[4] = PART(many[0].b);
	a[5] = WHOLE(&holder); a[6] = WHOLE(holder.in.f); a[7] = PART(&middle.in); a[8] = WHOLE(middle.in.f); a[9] = PART(&padded.c);
	a[10] = WHOLE(&other); a[11] = PART(other.b); a[12] = __builtin_object_size(&global, 2); a[13] = __builtin_object_size(global.b, 3);
}
