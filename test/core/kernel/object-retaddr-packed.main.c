// The harness of object-retaddr-packed.c: each address must stand behind a call of the very function that gave it.
#include <stdio.h>
#include <string.h>
#define PACKED __attribute__((packed))
union seat { long all; struct { int hall; short row; char place, side; } at; } PACKED;
struct fare { long cents; int zone; short tax; } PACKED;
struct parcel { char label; long grams; } PACKED;
struct chip { char kind; int worth; } PACKED;
struct crate { char mark; union seat from; int count; };
struct train { long number; int cars; char kind; long length; } PACKED;
struct pass { short year; char month, day; int holder; } PACKED;
struct stub { const void *asked_from; long sum; };
long seat_sold(union seat s, struct stub *out);
int fare_paid(struct stub *out, struct fare f, int paid);
void parcel_taken(struct parcel p, struct stub *out);
long crate_opened(int hands, struct crate c, struct stub *out);
long train_met(struct train t, struct stub *out, struct parcel p);
long queue_full(long a, long b, long c, long d, struct stub *out, union seat s, struct chip p);
struct pass pass_made(int holder, struct stub *out);
struct parcel parcel_packed(long grams, struct stub *out);
extern char __executable_start[], etext[];

/* whether a `call F` (e8 and its distance) ends at the address */
static const char *behind(const struct stub *s, const void *f)
{
	const char *a = s->asked_from;
	int far;

	if (a < __executable_start + 5 || a >= etext)
		return "outside";
	memcpy(&far, a - 4, 4);
	return (unsigned char)a[-5] == 0xe8 && a + far == (const char *)f ? "its call" : "elsewhere";
}
#define TELL(f, r) printf("%s: %s, sum %ld, gives %ld\n", #f, behind(&s, f), s.sum, (long)(r))

int main(void)
{
	struct stub s = { 0, 0 };
	union seat st = { .at = { 7, 12, 31, 2 } };
	struct fare f = { 1250, 3, 40 };
	struct parcel p = { 'x', 640 };
	struct chip h = { 6, 25 };
	struct crate c = { 9, { .at = { 88, 4, 1, 1 } }, 2 };
	struct train t = { 510, 8, 3, 204 };
	struct pass m;
	long r;

	r = seat_sold(st, &s); TELL(seat_sold, r);
	r = fare_paid(&s, f, 1400); TELL(fare_paid, r);
	r = fare_paid(&s, f, 1300); TELL(fare_paid, r);
	parcel_taken(p, &s); TELL(parcel_taken, 0);
	r = crate_opened(3, c, &s); TELL(crate_opened, r);
	r = crate_opened(1, c, &s); printf("too few hands: %ld\n", r);
	r = train_met(t, &s, p); TELL(train_met, r);
	r = queue_full(10, 20, 30, 40, &s, st, h); TELL(queue_full, r);
	m = pass_made(4711, &s); TELL(pass_made, m.holder + m.year + m.month + m.day);
	p = parcel_packed(600, &s); TELL(parcel_packed, p.grams + p.label);
	return 0;
}
