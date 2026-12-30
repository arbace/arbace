/* A row that an asm statement writes only where gcc knows a number, in an inner `static inline` function that gcc takes into an outer one, and of the outer gcc keeps one clone for the number its callers hand on: the row's code stands in the clone, though the text has it in a function of which the object knows nothing. 1: the outer alone calls the inner; 2: a function that has the number from its own caller calls the inner too, and gets the inner's work without a row; 3: another function calls the inner with a number of its own in the text, and has a row for that one in its own code. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`: watch_from_tower.constprop.0 with a row for `tower[3]`, ride_out.constprop.0 with one for `vessel[2]`, sweep_channel.constprop.0 with one for `buoy[2]`, buoy_off_the_bar with one for `buoy[5]`, and none of light_tower, light_vessel and lay_buoy, as itself or as a clone.
   Lights along a coast: one whose number is known beforehand is marked on the chart when it is lit. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-between.o */
/* c2r-left: vessel_in_a_gale gcc's object has a row of vessel in ride_out */
/* c2r-left: vessel_in_a_calm gcc's object has a row of vessel in ride_out */
/* c2r-left: channel_in_spring gcc's object has a row of buoy in sweep_channel */
/* c2r-left: channel_after_a_storm gcc's object has a row of buoy in sweep_channel */
/* c2r-left: buoy_off_the_bar gcc's object has a row of buoy there */
/* c2r-proof: tower_at_midsummer watch_from_tower 0 row tower */
/* c2r-proof: tower_in_winter watch_from_tower 0 row tower */
/* c2r-mutant: ck-row */
struct light { int oil, wick; short glass, reefs; int nights; };
struct sea { int fog, swell, tide; };
extern int oil_store, ships_in, horn;
int look_out(int hour);
void send_the_boat(int light, int why);
void log_line(const char *what, int light, int much);

/* 1. the lighthouses. The lamp is lit by whoever keeps the watch, and by nobody else */
struct light tower[7];
static inline int light_tower(int n, const struct sea *s, int hours)
{
	struct light *lamp = &tower[n];
	int burnt = hours * (2 + s->fog);
	/* on the chart: 8 bytes, which light; 4 bytes, how far from them it was lit; 4 bytes, "lit" */
	if (__builtin_constant_p(n))
		__asm__ volatile("1:\n"
			"	.pushsection .tower_chart, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.asciz \"lit\"\n"
			"	.popsection\n"
			: : "i" (lamp));
	if (lamp->oil < burnt) { lamp->oil += 50; oil_store -= 50; }
	lamp->oil -= burnt;
	lamp->wick--;
	return burnt;
}
static inline int watch_from_tower(int n, const struct sea *s, int hours)
{
	int burnt = light_tower(n, s, hours), seen = 0, lost = 0;
	for (int h = 0; h < hours; h++) {
		int sails = look_out(h);
		if (s->swell > 5) { log_line("heavy sea", n, s->swell); sails -= sails / 3; }
		if (sails > tower[n].reefs * 2) { send_the_boat(n, sails); lost++; }
		if (s->tide < 0 && sails > 0) { log_line("ships wait for the tide", n, sails); horn++; continue; }
		if (s->fog > 3) { horn += 2; if (horn > 100) { log_line("horn is hoarse", n, horn); horn = 0; } }
		seen += sails;
	}
	if (lost > 2) { log_line("a bad night", n, lost); ships_in -= lost; }
	if (seen > 30) { log_line("a busy night", n, seen); tower[n].nights += 2; } else tower[n].nights++;
	if (tower[n].glass > 4) { send_the_boat(n, 90); tower[n].glass = 0; }
	ships_in += seen;
	log_line("ships by the light", n, seen);
	return seen * 100 / (burnt + 1);
}
int tower_at_midsummer(const struct sea *s) { return watch_from_tower(3, s, look_out(0) & 7); }
int tower_in_winter(const struct sea *s, int hours) { return watch_from_tower(3, s, hours) + horn; }

/* 2. the lightships. Whoever rows past may light one as well, and says which */
struct light vessel[5];
static inline int light_vessel(int n, const struct sea *s, int hours)
{
	struct light *lamp = vessel + n;
	int burnt = hours + s->swell;
	if (__builtin_constant_p(n))
		__asm__ volatile("1:\n"
			"	.pushsection .vessel_chart, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.asciz \"lit\"\n"
			"	.popsection\n"
			: : "i" (lamp));
	lamp->oil -= burnt;
	lamp->wick -= s->fog;
	return burnt;
}
static inline int ride_out(int n, const struct sea *s, int hours)
{
	int burnt = light_vessel(n, s, hours), drift = 0;
	while (hours-- > 0) {
		int pull = s->tide * 2 + look_out(hours) - vessel[n].reefs;
		if (pull < 0) pull = -pull;
		if (pull > 12) { log_line("anchor drags", n, pull); drift += pull - 12; }
		if (drift > 40) { send_the_boat(n, drift); drift -= 40; vessel[n].reefs++; }
		if (s->swell > 7 && vessel[n].glass < 9) { vessel[n].glass++; log_line("glass cracked", n, vessel[n].glass); }
		if (s->fog > 2) { horn++; if (look_out(hours + 24) > 3) { log_line("a ship too near", n, horn); drift++; } }
	}
	if (drift > 0) { log_line("off the station", n, drift); ships_in--; }
	if (vessel[n].oil < 10) { send_the_boat(n, 91); vessel[n].oil += 60; oil_store -= 60; }
	if (vessel[n].wick < 3) { log_line("wick nearly gone", n, vessel[n].wick); vessel[n].wick = 20; horn += 5; }
	if (vessel[n].reefs > 8) { log_line("a new station wanted", n, vessel[n].reefs); vessel[n].reefs = 0; ships_in++; }
	if (vessel[n].glass > 6) { send_the_boat(n, vessel[n].glass); log_line("new glass", n, vessel[n].nights); vessel[n].glass -= 6; }
	if (vessel[n].nights > 60) { log_line("the crew goes ashore", n, vessel[n].nights); send_the_boat(n, 92); vessel[n].nights = 0; ships_in += 2; }
	if (horn > 200) { log_line("horn is hoarse", n, horn); horn -= look_out(48); }
	vessel[n].nights++;
	log_line("rode it out", n, drift);
	return drift * 10 + burnt;
}
int vessel_in_a_gale(const struct sea *s) { return ride_out(2, s, look_out(1) & 15); }
int vessel_in_a_calm(const struct sea *s, int hours) { return ride_out(2, s, hours) - ships_in; }
int row_past(int n, const struct sea *s) { return light_vessel(n, s, 1) + horn; }

/* 3. the buoys. The one off the bar is laid out by itself, whatever the channel wants */
struct buoy { long chain; int paint, weed; int depth, seals; };
struct buoy buoy[6];
extern int tar;
int sound_the_depth(int fathom);
static inline int lay_buoy(int n, const struct sea *s, int links)
{
	struct buoy *can = &buoy[n];
	int out = links + s->tide / 2;
	if (__builtin_constant_p(n))
		__asm__ volatile("1:\n"
			"	.pushsection .buoy_chart, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0\n"
			"	.word 1b - .\n"
			"	.asciz \"sea\"\n"
			"	.popsection\n"
			: : "i" (can));
	can->chain += out;
	can->paint--;
	return out;
}
static inline int sweep_channel(int n, const struct sea *s, int links)
{
	int out = lay_buoy(n, s, links), least = 99, shoals = 0;
	for (int f = 0; f < links; f += 2) {
		int deep = sound_the_depth(f) + s->tide;
		if (s->swell > 4) { log_line("lead line jumps", n, s->swell); deep -= s->swell / 2; }
		if (deep < 4) { log_line("a shoal", n, f); shoals++; if (deep < 1) { send_the_boat(n, 93); break; } }
		if (deep < least) least = deep;
		if (buoy[n].seals > 3) { log_line("seals on the buoy", n, buoy[n].seals); horn++; buoy[n].seals = 0; }
	}
	if (buoy[n].paint < 1) { if (tar < 8) { log_line("no tar left", n, tar); tar += 40; } tar -= 8; buoy[n].paint = 12; }
	if (buoy[n].weed > 20) { log_line("weed scraped off", n, buoy[n].weed); send_the_boat(n, 94); buoy[n].weed = 0; }
	if (least < buoy[n].depth) { log_line("the channel silts up", n, buoy[n].depth - least); buoy[n].depth = least; }
	if (shoals > 5) { send_the_boat(n, 95); log_line("channel closed", n, shoals); ships_in -= 3; }
	if (buoy[n].chain > 90) { log_line("chain taken in", n, 30); buoy[n].chain -= 30; }
	if (s->fog > 4) { log_line("swept by ear", n, s->fog); horn += sound_the_depth(0); }
	if (buoy[n].depth > 40) { log_line("too deep for the chain", n, buoy[n].depth); send_the_boat(n, 96); buoy[n].chain += buoy[n].depth - 40; }
	if (tar > 90) { log_line("tar sold in the harbour", n, tar - 90); oil_store += (tar - 90) / 3; tar = 90; }
	buoy[n].weed += 2;
	log_line("channel swept", n, least);
	return least * 100 + out;
}
int channel_in_spring(const struct sea *s) { return sweep_channel(2, s, look_out(2) + 10); }
int channel_after_a_storm(const struct sea *s, int links) { return sweep_channel(2, s, links) - tar; }
int buoy_off_the_bar(const struct sea *s, int links) { return lay_buoy(5, s, links) + sound_the_depth(3); }
