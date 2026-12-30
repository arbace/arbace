/* An assertion that no number its operands can have makes true (doc/core/SPEC.md §15.55): the number is cut, stands under a condition or is a loop's counter, so the call is in an arm
   that never runs. gcc 15.2 drops each at -O1, -O2 and -Os. The shapes where the same reckoning would be wrong are in object-numbers-refused.c. A tram line and its passengers.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-same-undef */
/* c2r-no-undef: past */
/* c2r-mutant: sites */
/* c2r-mutant: sites-range */
#define SEEN(x) __builtin_constant_p(x)
#define INTO static inline __attribute__((__always_inline__))
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
int fill(void *, size);
char *shed(size bytes) __attribute__((__alloc_size__(1), __malloc__));
/* N is over ROOM, or has come to END, and gcc knows it */
#define OVER(n, room) do { if ((n) > (room) && SEEN(n)) past(); } while (0)
/* the same as a value, 1 where it is over */
#define SPILT(n, room) ((n) > (room) ? SEEN(n) ? (past(), 1) : 1 : 0)
#define ENDED(n, end) do { if (SEEN(n) && (n) >= (end)) past(); } while (0)
/* N bytes go into a thing whose size gcc may know; a function for each that asks, so that a reason names the shape */
#define FITS(name) INTO void name(void *box, size n) { OVER(n, __builtin_object_size(box, 0)); }
FITS(fits_tram) FITS(fits_stub) FITS(fits_lamps) FITS(fits_card) FITS(fits_bin)
/* a queue gets on, a tram after the other; what is left of it is less each time */
int boarded(int queue)
{
	int log = 1;
	while (queue > 0) {
		char tram[48];
		size on = sizeof tram;
		if (queue <= 47) on = queue;
		fits_tram(tram, on);
		log = (log * 3 + fill(tram, on)) % 1009;
		queue -= on;
	}
	return log;
}
/* a ticket's worth by the day, a number each, two of them from functions of the unit, and no more than was paid */
static int short_trip(int *zones) { ++*zones; return 14; }
static int long_trip(int *zones) { *zones = ask(*zones) * 2; return 40; }
long ticketed(int day, size paid)
{
	int stub[10], zones = day + 1;
	size worth;
	switch (ask(day) % 3) {
	case 0: worth = 6; break;
	case 1: worth = short_trip(&zones); break;
	default: worth = long_trip(&zones);
	}
	worth = paid < worth ? paid : worth;
	fits_stub(stub, worth);
	return fill(stub, worth) * 100 + zones;
}
/* the length of a row handed in with it, in a function inlined that writes its own parameter */
INTO int lamps(int *row, size lit, const size all) { if (lit > all) lit = all; fits_lamps(row, lit); return fill(row, lit) - row[6]; }
int lighted(size lit) { int row[7] = { 1, 2, 3 }; return lamps(row, lit, sizeof row); }
/* a parameter written again on one way of three */
static int punch(char *card, unsigned holes) { if (holes > 24) holes = 24; else if (holes == 24) card[0] = 9; else card[holes] = 2; fits_card(card, holes); return fill(card, holes) + card[23]; }
int punched(unsigned holes) { char card[24] = { 4 }; return punch(card, holes); }
/* begun anew in each round, into a block of a known size */
long sanded(size sand)
{
	char *bin = shed(250);
	long spread = 0;
	for (int round = 1; sand; round++) {
		size load = 250;
		if (sand < load) load = sand;
		fits_bin(bin, load);
		spread += fill(bin, load) * round;
		sand -= load;
	}
	return spread;
}
/* counters that never come to as many as they are asked for: the timetable */
unsigned timetable(void)
{
	unsigned sum = 11;
	for (unsigned tram = 0; tram < 9; tram++) {
		ENDED(tram, 10);
		for (unsigned stop = 0; stop < 30; stop++) { ENDED(stop, 31); sum = sum * 7 + tram * 40 + stop; }
	}
	return sum;
}
/* counted up from 0, asked where there is one at least */
int late(int trams) { unsigned n = 0; for (int i = 1; i <= trams; i++) n += (ask(i) % 4 == 2); if (n == 0) return -3; if (SEEN(n < 1) && n < 1) past(); return trams * 100 + n; }
/* cut, then less a number that is cut together with it */
int seated(size people, unsigned bags) { unsigned seats = people < 44 ? people : 44; if (bags < 8 && seats + bags > 44) seats = 44 - bags; OVER(seats, 44); return seats * 2 + 1; }
/* two cuts whose sum fits; a number that may be negative, cut at both ends */
int coupled(size front, size rear) { front = front < 25 ? front : 25; rear = rear < 12 ? rear : 12; if (SPILT(front + rear, 37)) return -1; return front * 50 + rear; }
int heated(int degrees) { if (degrees < 0) degrees = 0; if (degrees > 26) degrees = 26; OVER((size)degrees, 26); return degrees; }
/* a way that returned before */
int hopped(size stops) { if (stops > 12) return -ask(stops); return SPILT(stops, 12) ? -1 : (int)stops * 9; }
/* a counter's last number is the most there is, up, down and past its loop */
int uphill(void) { int log = 2; for (size m = 0; m <= 21; m++) { OVER(m, 21); log = (log * 5 + ask(m)) % 991; } return log; }
int downhill(void) { int log = 0; for (size m = 21; m; m--) { OVER(m, 21); log = (log + ask(m)) * 3 % 983; } return log; }
int terminus(void) { size m = 0; do { ask(m); m++; } while (m < 21); OVER(m, 21); return m; }
