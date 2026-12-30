// Fixture of c2r's objects: a union that asks for room with an unnamed bit-field, left out where its named members have the size and the
// alignment without it. Where they have not, or one is floating, or the bit-field has a name, the function stays in C.
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: a union's bit-field */
/* c2r-left: named wider raised floating */
/* c2r-mutant: union-room */

/* the room is no more than a pointer has */
struct coat {
	union { const char *owner; int : 32; };
	char hook;
};
union tally { long total; short part; long : 40; };
struct lane { union tally in; union { short left; int : 9, : 0; int both; } out; char open; };

_Static_assert(sizeof(struct coat) == 16 && sizeof(struct lane) == 16, "the room asked adds none");

int coat_hung(struct coat *rail, int hooks, const char *owner)
{
	for (int i = 0; i < hooks; i++) {
		if (rail[i].owner)
			continue;
		rail[i] = (struct coat){ .owner = owner, .hook = 'a' + i };
		return i;
	}
	return -1;
}

const char *coat_fetched(struct coat *rail, char hook)
{
	struct coat was = rail[hook - 'a'];

	rail[hook - 'a'].owner = 0;
	return was.hook == hook ? was.owner : 0;
}

/* by value, in a register */
long tally_sum(union tally a, union tally b)
{
	return a.total + b.part;
}

union tally lane_closed(struct lane *l, short late)
{
	union tally end = l->in;

	end.total -= l->out.both;
	l->out.left = late;
	l->open = 0;
	return end;
}

/* each of these stays in C */
union dial { int whole; int low : 12; };
int named(union dial *d, int turn) { d->low = turn; return d->whole; }

union slot { short coin; long : 40; };
int wider(union slot *row, int n) { int sum = 0; while (n--) sum += row[n].coin; return sum + (int)sizeof(*row); }

union step { short high; int : 8; } __attribute__((aligned(4)));
int raised(union step *s) { return s[1].high * 10 + (int)_Alignof(union step); }

union scale { float grams; int : 32; };
float floating(union scale *s, float tare) { s->grams -= tare; return s->grams; }
