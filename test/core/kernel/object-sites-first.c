/* What a pointer in an object of a fixed address holds from the start: gcc 15.2 has the size behind it where the object is const, or static and only read in the unit, whole or in parts, through
   another such pointer too; none where another unit may write it, nor of a volatile one, a null one, a static one in a section, marked `used` or with an alias, or of an element
   whose number the running program has (doc/core/SPEC.md §15.83). Judged with object-sites-first.main.c, against gcc's object; object-sites-first-*.c are the ones that are refused.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: os-first */
/* c2r-mutant: os-first-open */
/* c2r-mutant: os-constant-part */
typedef unsigned long size;
struct part { int a, b; char tag[8]; };
struct jar { int id; long *notes; const char *name; struct part *in; union { char *over; long other; }; };
struct crate { int n; struct jar one, row[2]; };
#define ALWAYS static inline __attribute__((__always_inline__))
#define ROOM(p) ((long)__builtin_object_size(p, 0))
#define PART(p) ((long)__builtin_object_size(p, 1))
#define ASKED(p) ((long)__builtin_dynamic_object_size(p, 0))
static long few[8];
static struct { int head; struct part part; char rest[12]; } big;
static long *at = few, *further = few + 3, *none_yet;
static long *const always = few;
long *anyone = few;
extern long *const later;
static long *volatile restless = few;
static long *apart __attribute__((__section__(".data.apart"))) = few;
static long *marked __attribute__((__used__)) = few;
static long *twice = few;
extern long *twice_too __attribute__((__alias__("twice")));
long *const weak_one __attribute__((__weak__)) = few;
static struct jar quiet = { 1, few + 1, "abc", &big.part, { big.rest } };
static const struct jar fixed = { .notes = few + 2, .id = 4, .in = &big.part, .over = 0, .name = "abcdef" };
static const struct jar *seen = &fixed, *const seen_always = &fixed;
static const struct jar row[] = { { 1, few }, { 2, few + 4 }, [3] = { 3, few + 5 } };
static const char *const names[] = { "a", "abc", "abcdef" };
static const struct crate deep = { 1, { 2, few }, { { 3, few + 6 }, { .notes = few + 7 } } };
long *const later = few + 1;
void simple(long *a)
{
	static long *own = few + 2; static struct part *const mine = &big.part;
	long *copy = at;
	a[0] = ROOM(at); a[1] = PART(at); a[2] = ASKED(at); a[3] = ROOM(further); a[4] = ROOM(none_yet); a[5] = ROOM(always); a[6] = ROOM(anyone); a[7] = ROOM(later); a[8] = ROOM(restless);
	a[9] = ROOM(apart); a[10] = ROOM(marked); a[11] = ROOM(twice); a[12] = ROOM(weak_one); a[13] = ROOM(own); a[14] = PART(mine->tag); a[15] = ROOM(copy + 1);
}
void inside(long *a, int k)
{
	struct jar all = quiet;
	a[0] = ROOM(quiet.notes); a[1] = ROOM(quiet.name); a[2] = PART(quiet.in); a[3] = PART(&quiet.in->b); a[4] = PART(quiet.in->tag); a[5] = PART(quiet.over); a[6] = ROOM(fixed.notes);
	a[7] = ROOM(fixed.name); a[8] = PART(&fixed.in->b); a[9] = ROOM(fixed.over); a[10] = ROOM((&fixed)->notes); a[11] = ROOM(seen->notes); a[12] = ROOM(seen_always->name); a[13] = ROOM(row[1].notes);
	a[14] = ROOM(row[2].notes); a[15] = ROOM(row[3].notes); a[16] = ROOM(names[1]); a[17] = ROOM(names[1 + 1]); a[18] = ROOM(names[k]); a[19] = ROOM(deep.one.notes); a[20] = ROOM(deep.row[1].notes);
	a[21] = all.id;
}
