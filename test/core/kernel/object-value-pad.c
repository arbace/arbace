// Fixture of c2r's objects: a structure's value that comes from no memory (a conditional, a call, a literal given away) leaves its padding
// zero, whatever its shape, and what is padding in one member of a union but data in another stays.
/* c2r-flags: -fno-strict-overflow -fno-strict-aliasing -fno-delete-null-pointer-checks -ftrivial-auto-var-init=zero -fzero-init-padding-bits=all */
/* c2r-mutant: value-pad */
/* c2r-mutant: pad-union */
/* c2r-mutant: union-hole */
/* c2r-mutant: give-pad */
/* c2r-mutant: give-line */
/* c2r-mutant: value-union */

/* three scalars, a hole behind the first and one at the end */
struct plate { char dish; long price; short table; };
/* its only hole lies in the union's second member */
struct letter { long stamp; union { short street; struct { short floor; long box; } in; } to; };
/* one byte of the second member's hole is the first's data */
struct card { long number; union { short both; struct { char left; long right; } one; } of; };
/* the first member's hole is the second's data */
struct shelf { union { struct { char row; long book; } one; struct { long from, till; } span; } at; long weight; };
/* two scalars under an alignment of the structure's own */
struct lamp { long hours; char lit; } __attribute__((aligned(32)));

void plate_filled(struct plate *p, int late, long price)
{
	*p = late ? (struct plate){ 's', price / 2, 40 } : (struct plate){ .dish = 'r', .price = price, .table = 7 };
}

void letter_sent(struct letter *l, int inside, long box)
{
	*l = inside ? (struct letter){ 85, { .in = { 3, box } } } : (struct letter){ .stamp = 70, .to.in.box = box + 1 };
}

void card_dealt(struct card *c, int red, long right)
{
	*c = red ? (struct card){ 6, { .one = { 3, right } } } : (struct card){ .number = 9, .of.one.right = right + 1 };
}

void shelf_spanned(struct shelf *s, int wide, long from, char row)
{
	*s = wide ? (struct shelf){ { .span = { from, from + 90 } }, 12 } : (struct shelf){ { .one = { row, from + 9 } }, 3 };
}

/* one member written, the other read */
long __attribute__((noinline)) shelf_hole(char row, long book)
{
	struct shelf s = { .at.one = { row, book } };

	return s.at.span.from ^ s.at.span.till;
}

/* given to a caller */
struct plate plate_empty(short table)
{
	return (struct plate){ .dish = '-', .table = table };
}

struct lamp lamp_lit(long hours)
{
	return (struct lamp){ hours + 1, 1 };
}

struct letter letter_back(int street)
{
	return (struct letter){ .stamp = -1, .to.in = { street, street * 3L } };
}

/* given to a callee */
long plate_seen(struct plate p);
long plate_shown(long price)
{
	return plate_seen((struct plate){ 'q', price, 2 });
}

/* through a call, into memory */
void lamp_hung(struct lamp *l, long hours)
{
	*l = lamp_lit(hours);
}
