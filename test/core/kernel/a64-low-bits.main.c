/* a64-low-bits.c's harness: the street is a buffer that begins at a multiple of 64; every function gets one address in it that's in step and some that aren't. A line a call: the function's name, by how many bytes the address was out of step, what the function gave or wrote, and what the sergeant heard, a report's number and the steps, or silence.
   Arbace's own, EPL-1.0. */
int printf(const char *, ...);
void *memcpy(void *, const void *, unsigned long);

struct rank;
struct wagon;
long count_the_beats(const long *row, long beats);
int hand_out_the_sticks(struct rank *r, long sticks);
long listen_to_the_row(long *row);
void set_the_pace(long *row, int pace);
int count_the_wheels(const struct wagon *w);
void strike_up(long *row, long tune);

static char street[192] __attribute__((__aligned__(64)));
static char heard[64][2];
static int reports, corners_to_come;

void report_to_the_sergeant(int which, unsigned long steps)
{
	heard[reports][0] = which;
	heard[reports++][1] = steps;
}
int another_corner(int so_far) { return so_far < corners_to_come; }

static void tell(const char *name, int out, long gave)
{
	printf("%s %d: %ld,", name, out, gave);
	if (!reports)
		printf(" silence");
	for (int i = 0; i < reports; i++)
		printf(" report %d of %d", heard[i][0], heard[i][1]);
	printf("\n");
	reports = 0;
}
static char *march(int to, long with) { return memcpy(street + to, &with, sizeof with); }
static long look(int at) { long there; memcpy(&there, street + at, sizeof there); return there; }

int main(void)
{
	int out;
	for (out = 0; out < 8; out = out ? out * 2 : 1)
		tell("count_the_beats", out, count_the_beats((const long *)march(64 + out, 30 + out), 1000));
	for (out = 0; out < 8; out = out ? out * 2 : 1) {
		corners_to_come = 3 - out % 3;
		int corners = hand_out_the_sticks((struct rank *)(street + 64 + out), 200 + out);
		tell("hand_out_the_sticks", out, look(72 + out) * 10 + corners);
	}
	for (out = 0; out < 8; out = out ? out * 2 : 1)
		tell("listen_to_the_row", out, listen_to_the_row((long *)march(80 + out, 5 + out)));
	for (out = 0; out < 8; out = out ? out * 2 : 1) {
		set_the_pace((long *)(street + 88 + out), 11 + out);
		tell("set_the_pace", out, look(88 + out));
	}
	for (out = 0; out < 32; out = out ? out * 2 : 2)
		tell("count_the_wheels", out, count_the_wheels((const struct wagon *)march(128 + out, 16 + out)));
	for (out = 0; out < 8; out = out ? out * 2 : 1) {
		strike_up((long *)(street + 96 + out), 60 + out);
		tell("strike_up", out, look(96 + out));
	}
	return 0;
}
