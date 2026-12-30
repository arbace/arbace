// Fixture of c2r's objects: the return address beside packed structures and unions given by value: fields at their own alignment take
// registers, one field that is not puts the whole on the stack.
#define PACKED __attribute__((packed))

/* c2r-mutant: ra-packed */
/* c2r-mutant: ra-unaligned */
/* c2r-mutant: ra-reg */

union seat { long all; struct { int hall; short row; char place, side; } at; } PACKED;	/* one register */
struct fare { long cents; int zone; short tax; } PACKED;				/* 14 bytes, two registers */
struct parcel { char label; long grams; } PACKED;					/* grams at 1: on the stack */
struct chip { char kind; int worth; } PACKED;						/* worth at 1: on the stack */
struct crate { char mark; union seat from; int count; };				/* a packed part at 1: on the stack */
struct train { long number; int cars; char kind; long length; } PACKED;			/* 21 bytes: on the stack */
struct pass { short year; char month, day; int holder; } PACKED;

struct stub { const void *asked_from; long sum; };

long seat_sold(union seat s, struct stub *out)
{
	out->asked_from = __builtin_return_address(0);
	out->sum = s.at.hall * 100L + s.at.row * 10 + s.at.place - s.at.side;
	return s.all;
}

int fare_paid(struct stub *out, struct fare f, int paid)
{
	out->sum = f.cents + f.zone * f.tax;
	out->asked_from = __builtin_return_address(0);
	return paid >= out->sum ? 0 : -1;
}

void parcel_taken(struct parcel p, struct stub *out)
{
	out->asked_from = __builtin_return_address(0);
	out->sum = p.label == 'x' ? -p.grams : p.grams;
}

long crate_opened(int hands, struct crate c, struct stub *out)
{
	const void *who = __builtin_return_address(0);

	if (hands < c.count)
		return -1;
	out->asked_from = who;
	out->sum = c.from.at.row + c.mark;
	return c.from.at.hall;
}

/* two on the stack, a register between them */
long train_met(struct train t, struct stub *out, struct parcel p)
{
	out->asked_from = __builtin_return_address(0);
	out->sum = t.number * t.cars + p.grams;
	return t.length - t.kind;
}

/* every register taken: the address stands after the chip's word */
long queue_full(long a, long b, long c, long d, struct stub *out, union seat s, struct chip p)
{
	out->sum = a - b + c - d + p.worth;
	out->asked_from = __builtin_return_address(0);
	return s.at.place + p.kind;
}

/* a result in a register, and one through the hidden pointer */
struct pass pass_made(int holder, struct stub *out)
{
	struct pass made = { .year = 2031, .month = 5, .day = holder % 28, .holder = holder };

	out->asked_from = __builtin_return_address(0);
	out->sum = made.day;
	return made;
}

struct parcel parcel_packed(long grams, struct stub *out)
{
	struct parcel made = { grams > 500 ? 'L' : 's', grams + 20 };

	out->asked_from = __builtin_return_address(0);
	out->sum = made.grams;
	return made;
}
