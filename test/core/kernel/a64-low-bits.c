/* An address is used first and asked about afterwards. By C's rules an access through a `long *` happens only at a multiple of eight, and a compiler may conclude from it that a later question about the lowest three bits can only be answered with no. gcc doesn't conclude that, and a program that's compiled by it may count on the answer. Here every function is handed addresses that are no such multiples, which this machine reads and writes like all others, and has to say so. The question comes in five ways behind the access: with the number taken before it, behind a loop that somebody else ends, behind a volatile read, in an inline function that gives the bits back, and about five bits, because the type says it's aligned to 32. Only strike_up asks first and writes afterwards.
   A parade: the drummers march eight abreast, and who's out of step is reported to the sergeant. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-aliasing -fno-pie */
/* c2r-under: mask-proved */
/* c2r-without: infer-alignment count_the_beats count_the_wheels hand_out_the_sticks listen_to_the_row set_the_pace */
struct rank { unsigned int boots; char plume, buttons; long sticks; };
struct wagon { int wheels; int trumpets; long miles; } __attribute__((__aligned__(32)));

void report_to_the_sergeant(int which, unsigned long steps);
int another_corner(int so_far);

/* a read, whose value goes into the sum; the number of the address is older than the read */
long count_the_beats(const long *row, long beats)
{
	unsigned long step = (unsigned long)row;
	beats += *row;
	switch (step & 7) {
	case 0:
		break;
	default:
		report_to_the_sergeant(1, step & 7);
	}
	return beats;
}

/* a member is written, then the parade goes round some corners, as many as somebody else says, then the question */
int hand_out_the_sticks(struct rank *r, long sticks)
{
	int corners = 0;
	r->sticks = sticks;
	while (another_corner(corners))
		corners++;
	if (corners > 1) {
		unsigned long out = (unsigned long)&r->sticks % sizeof(long);
		if (out)
			report_to_the_sergeant(2, out);
	} else if ((unsigned long)&r->sticks % sizeof(long))
		report_to_the_sergeant(3, (unsigned long)&r->sticks % sizeof(long));
	return corners;
}

/* a volatile read */
long listen_to_the_row(long *row)
{
	long loud = *(const volatile long *)row;
	if (((unsigned long)row & 7) == 0)
		return loud;
	report_to_the_sergeant(4, (unsigned long)row & 7);
	return -loud;
}

static inline unsigned long out_of_step(const long *row)
{
	return (unsigned long)row & 7;
}

/* a write, and the bits come back from another function */
void set_the_pace(long *row, int pace)
{
	*row = pace * 4L;
	unsigned long out = out_of_step(row);
	if (out)
		report_to_the_sergeant(5, out);
}

/* the wagon with the big drum: it's aligned to 32, its first member has 4 bytes and is read */
int count_the_wheels(const struct wagon *w)
{
	int wheels = w->wheels;
	unsigned long out = (unsigned long)w & 31;
	if (out != 0)
		report_to_the_sergeant(6, out);
	return wheels + 1;
}

/* asked first, written afterwards: here nothing can be concluded */
void strike_up(long *row, long tune)
{
	unsigned long out = (unsigned long)row & 7;
	if (out)
		report_to_the_sergeant(7, out);
	*row = tune ^ 1;
}
