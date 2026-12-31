/* A row that an asm statement writes only where gcc knows a number is in the object, and yet gcc doesn't know the number everywhere in the same function: of each inline function but pass_tunnel there is one copy for three callers with three numbers, the row is in it, and the other question about the same number is answered 0 there, so the arm for a number from the list is the one that's called. The row names one fixed element, by its number in the text. Its question stands 1: inside an `if` for one number; 2: on `n - n`, which is always known; 3: after a return that leaves one number, the other question before it; 4: in one case of a `switch`, the other after it; 6: behind a test of a local that got its value where the number is a certain one, the other after it. 5, for contrast: one question alone, and all callers hand on the same number; there the clone, pass_tunnel.constprop.0, has the row, which names the parameter's element, and calls the arm for a number known by heart. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A railway: what is served, set, crossed, closed and passed on the way of a train. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-elsewhere.o */
/* c2r-left: morning_mail gcc's object has a row of station in stop_at_station */
/* c2r-left: noon_express gcc's object has a row of station in stop_at_station */
/* c2r-left: night_goods gcc's object has a row of station in stop_at_station */
/* c2r-left: bridge_for_the_mail gcc's object has a row of bridge in cross_bridge */
/* c2r-left: bridge_for_the_express gcc's object has a row of bridge in cross_bridge */
/* c2r-left: bridge_for_the_goods gcc's object has a row of bridge in cross_bridge */
/* c2r-left: crossing_for_the_mail gcc's object has a row of crossing in close_crossing */
/* c2r-left: crossing_for_the_express gcc's object has a row of crossing in close_crossing */
/* c2r-left: crossing_for_the_goods gcc's object has a row of crossing in close_crossing */
/* c2r-proof: tunnel_for_the_express pass_tunnel 0 row tunnel */
/* c2r-proof: tunnel_for_the_mail pass_tunnel 0 row tunnel */
/* c2r-mutant: ck-row-sum */
/* c2r-mutant: ck-row-way */
/* c2r-mutant: ck-row-named */
/* an entry on a slate: 8 bytes, which one; 4 bytes, how far from them the place lies that wrote it; 4 bytes of chalk */
#define CHALK(slate, which) \
	__asm__ volatile("1:\n" \
		"	.pushsection " slate ", \"a\"\n" \
		"	.balign 8\n" \
		"	.quad %c0\n" \
		"	.word 1b - .\n" \
		"	.asciz \"own\"\n" \
		"	.popsection\n" \
		: : "i" (which))

struct post { int coal, water; short carts, lamps; int trains; };
struct train { int wagons, minutes_late, passengers; };
extern int coal_yard, on_the_way, waiting;
int ask_down_the_line(int what);
void telegraph(const char *what, int post, int much, int late);
void whistle(int post, int why);
void write_up(const char *when, int post, int coal, int water, int carts, int lamps, int trains);

/* 1. the stations. Number 4 has a buffet, and is chalked up where it is served */
struct post station[8];
void station_by_heart(int n);
void station_from_the_list(int n);
static inline int stop_at_station(int n, const struct train *t, int doors)
{
	int off = 0, on = 0;
	if (n == 4) {
		struct post *buffet = &station[4];
		if (__builtin_constant_p(n))
			CHALK(".station_slate", buffet);
		buffet->water -= t->passengers / 9;
	}
	if (__builtin_constant_p(n))
		station_by_heart(n);
	else
		station_from_the_list(n);
	write_up("the station before", n, station[n].coal, station[n].water, station[n].carts, station[n].lamps, station[n].trains);
	for (int d = 0; d < doors; d++) {
		int steps = ask_down_the_line(d);
		if (steps > 20) { telegraph("a crowd at the door", n, steps, d); whistle(n, 1); steps = 20; }
		if (station[n].lamps < 2) { telegraph("too dark to alight", n, d, steps); station[n].lamps++; continue; }
		off += steps;
		on += waiting > 6 ? 6 : waiting;
	}
	waiting -= on;
	if (off > on) { telegraph("the train grows empty", n, off - on, t->minutes_late); on_the_way -= off - on; }
	if (station[n].carts > 3) { telegraph("carts to be cleared", n, station[n].carts, off); station[n].carts -= 3; whistle(n, 2); }
	if (station[n].coal < 50) { coal_yard -= 200; station[n].coal += 200; telegraph("coal sent", n, 200, coal_yard); }
	if (station[n].water < 30) { telegraph("the tank is low", n, station[n].water, on); station[n].water += 100; }
	if (t->minutes_late > 10) { whistle(n, t->minutes_late); telegraph("late", n, t->minutes_late, on); }
	if (waiting < 0) { telegraph("miscounted", n, waiting, off); waiting = 0; }
	if (on > 40) { telegraph("no seats left", n, on, off); whistle(n, on); waiting += 4; on -= 4; }
	if (station[n].lamps > 9) { telegraph("lamps to spare", n, station[n].lamps, on_the_way); station[n].lamps -= 2; }
	station[n].trains++;
	write_up("the station after", n, station[n].coal, station[n].water, station[n].carts, station[n].lamps, station[n].trains);
	telegraph("left", n, on, off);
	return on - off;
}
int morning_mail(const struct train *t) { return stop_at_station(1, t, ask_down_the_line(1)); }
int noon_express(const struct train *t, int doors) { return stop_at_station(4, t, doors) + waiting; }
int night_goods(const struct train *t, int doors) { return stop_at_station(6, t, doors + 1); }

/* 2. the signals. Whichever is set, the first of the row, number 0, has to be lit with it, and is chalked up. The first question is on `n - n`, which is 0 for every signal and says nothing of n; the row names number 0 outright */
struct post signal[9];
void signal_by_heart(int n);
void signal_from_the_list(int n);
static inline int set_signal(int n, const struct train *t, int arms)
{
	int set = 0;
	struct post *first = &signal[0];
	if (__builtin_constant_p(n - n))
		CHALK(".signal_slate", first);
	first->lamps |= 1;
	if (__builtin_constant_p(n))
		signal_by_heart(n);
	else
		signal_from_the_list(n);
	while (arms-- > 0) {
		int pull = ask_down_the_line(arms) + signal[n].carts;
		if (pull > 30) { telegraph("the wire sticks", n, pull, arms); whistle(n, 3); signal[n].carts++; }
		if (t->wagons > 25 && pull > 9) { telegraph("a long train", n, t->wagons, pull); set++; }
		if (signal[n].coal > 0) { signal[n].coal--; continue; }
		if (pull < 0) { telegraph("the arm has dropped", n, pull, set); set = 0; break; }
		set++;
	}
	if (signal[n].lamps < 1) { telegraph("the lamp is out", n, set, t->minutes_late); whistle(n, 4); signal[n].lamps = 1; }
	if (signal[n].water > 12) { telegraph("rust on the wire", n, signal[n].water, set); signal[n].water = 0; }
	if (on_the_way > 8) { telegraph("the line is full", n, on_the_way, set); whistle(n, on_the_way); on_the_way--; }
	if (t->minutes_late < 0) { telegraph("too early", n, t->minutes_late, set); waiting += 2; }
	if (signal[n].trains > 1000) { telegraph("a thousand trains", n, signal[n].trains, set); signal[n].trains -= 1000; coal_yard += 5; }
	if (set > 3) { whistle(n, set); telegraph("all arms down", n, set, t->wagons); }
	if (set == 0) { telegraph("nothing set", n, arms, t->passengers); whistle(n, 13); }
	signal[n].trains++;
	write_up("the signal after", n, signal[n].coal, signal[n].water, signal[n].carts, signal[n].lamps, signal[n].trains);
	telegraph("signal set", n, set, first->lamps);
	return set;
}
int signal_for_the_mail(const struct train *t) { return set_signal(2, t, ask_down_the_line(2)); }
int signal_for_the_express(const struct train *t, int arms) { return set_signal(5, t, arms) + on_the_way; }
int signal_for_the_goods(const struct train *t, int arms) { return set_signal(7, t, arms * 2); }

/* 3. the bridges. Only number 3 can be opened, and what comes last is for that one alone */
struct post bridge[6];
void bridge_by_heart(int n);
void bridge_from_the_list(int n);
static inline int cross_bridge(int n, const struct train *t, int spans)
{
	int load = t->wagons * 12, groans = 0;
	if (__builtin_constant_p(n))
		bridge_by_heart(n);
	else
		bridge_from_the_list(n);
	for (int s = 0; s < spans; s++) {
		int bend = load / 10 + ask_down_the_line(s);
		if (bend > 40) { telegraph("the span groans", n, s, bend); groans++; whistle(n, 5); }
		if (bend > 60) { telegraph("wagons left behind", n, s, load); load -= 24; coal_yard += 2; }
		if (t->passengers > 200 && s == 0) { telegraph("walk across, please", n, t->passengers, bend); waiting += t->passengers; }
	}
	on_the_way += load;
	telegraph("crossed", n, load, groans);
	if (groans > 2) { telegraph("the smith is sent for", n, groans, t->minutes_late); coal_yard -= 3; whistle(n, 6); }
	if (bridge[n].lamps < 4) { telegraph("too few lamps", n, bridge[n].lamps, groans); bridge[n].lamps = 4; }
	if (bridge[n].carts > 0) { telegraph("carts must wait", n, bridge[n].carts, load); waiting += bridge[n].carts; bridge[n].carts = 0; }
	if (bridge[n].coal < 20) { telegraph("the hut wants coal", n, bridge[n].coal, coal_yard); bridge[n].coal += 40; coal_yard -= 40; }
	if (t->minutes_late > 7) { telegraph("not a minute made up", n, t->minutes_late, load); whistle(n, 7); }
	if (load > 300) { telegraph("over the weight", n, load, groans); whistle(n, load); load = 300; }
	if (on_the_way > 900) { telegraph("the line is heavy", n, on_the_way, load); on_the_way -= load; }
	bridge[n].trains++;
	write_up("the bridge after", n, bridge[n].coal, bridge[n].water, bridge[n].carts, bridge[n].lamps, bridge[n].trains);
	if (n != 3)
		return groans;
	struct post *swing = &bridge[3];
	if (__builtin_constant_p(n))
		CHALK(".bridge_slate", swing);
	if (swing->water > 5) { telegraph("ships below", n, swing->water, load); swing->water -= 5; }
	telegraph("opened and shut", n, swing->trains, load);
	return groans + 1;
}
int bridge_for_the_mail(const struct train *t) { return cross_bridge(0, t, ask_down_the_line(4)); }
int bridge_for_the_express(const struct train *t, int spans) { return cross_bridge(3, t, spans) * 2; }
int bridge_for_the_goods(const struct train *t, int spans) { return cross_bridge(5, t, spans) - waiting; }

/* 4. the crossings. Each has its own custom, and the one at the mill, number 2, is chalked up */
struct post crossing[7];
void crossing_by_heart(int n);
void crossing_from_the_list(int n);
static inline int close_crossing(int n, const struct train *t, int gates)
{
	int shut = 0;
	switch (n) {
	case 0:
		whistle(n, 8);
		waiting++;
		break;
	case 2: {
		struct post *mill = &crossing[2];
		if (__builtin_constant_p(n))
			CHALK(".crossing_slate", mill);
		mill->carts += 2;
		break;
	}
	case 5:
		telegraph("sheep on the line", n, t->wagons, gates);
		on_the_way--;
		break;
	}
	if (__builtin_constant_p(n))
		crossing_by_heart(n);
	else
		crossing_from_the_list(n);
	write_up("the crossing before", n, crossing[n].coal, crossing[n].water, crossing[n].carts, crossing[n].lamps, crossing[n].trains);
	while (shut < gates) {
		int push = ask_down_the_line(shut + 7);
		if (push > 15) { telegraph("the gate is stiff", n, push, shut); crossing[n].coal -= 1; whistle(n, 9); }
		if (crossing[n].carts > 8) { telegraph("too many carts", n, crossing[n].carts, shut); crossing[n].carts -= 4; continue; }
		if (push < 2) { telegraph("the gate swings back", n, push, shut); waiting += 3; }
		shut++;
	}
	if (crossing[n].lamps == 0) { telegraph("no red lamp", n, shut, t->minutes_late); crossing[n].lamps = 2; }
	if (t->wagons > 30) { telegraph("a long wait", n, t->wagons, shut); waiting += t->wagons / 10; whistle(n, 10); }
	if (crossing[n].water > 9) { telegraph("the road is flooded", n, crossing[n].water, shut); crossing[n].water -= 3; }
	if (coal_yard < 0) { telegraph("no coal for the hut", n, coal_yard, shut); coal_yard = 10; }
	if (crossing[n].coal < 5) { telegraph("the hut is cold", n, crossing[n].coal, coal_yard); crossing[n].coal += 10; coal_yard -= 10; }
	if (waiting > 50) { telegraph("half the village waits", n, waiting, shut); whistle(n, waiting); }
	if (on_the_way > 12) { telegraph("no peace today", n, on_the_way, shut); crossing[n].lamps++; }
	crossing[n].trains++;
	write_up("the crossing after", n, crossing[n].coal, crossing[n].water, crossing[n].carts, crossing[n].lamps, crossing[n].trains);
	telegraph("gates shut", n, shut, waiting);
	return shut;
}
int crossing_for_the_mail(const struct train *t) { return close_crossing(5, t, ask_down_the_line(5)); }
int crossing_for_the_express(const struct train *t, int gates) { return close_crossing(2, t, gates) + 1; }
int crossing_for_the_goods(const struct train *t, int gates) { return close_crossing(6, t, gates) - on_the_way; }

/* 5. the tunnel. There are three, and every train of this line goes through number 1 */
struct post tunnel[3];
void tunnel_by_heart(int n);
void tunnel_from_the_list(int n);
static inline int pass_tunnel(int n, const struct train *t, int windows)
{
	struct post *hole = &tunnel[n];
	int smoke = t->wagons / 4;
	if (__builtin_constant_p(n)) {
		CHALK(".tunnel_slate", hole);
		tunnel_by_heart(n);
	} else
		tunnel_from_the_list(n);
	for (int w = 0; w < windows; w++) {
		int open = ask_down_the_line(w);
		if (open > 0) { telegraph("shut the window", n, w, open); smoke += open; }
		if (smoke > 50) { telegraph("they cough", n, w, smoke); whistle(n, 11); smoke -= 20; }
	}
	if (hole->lamps < 3) { telegraph("lamps out inside", n, hole->lamps, smoke); hole->lamps = 3; }
	if (hole->water > 25) { telegraph("water drips", n, hole->water, smoke); hole->water = 0; whistle(n, 12); }
	if (t->minutes_late > 5) { telegraph("made up a minute", n, t->minutes_late, smoke); on_the_way++; }
	hole->trains++;
	telegraph("through", n, smoke, windows);
	return smoke;
}
int tunnel_for_the_mail(const struct train *t) { return pass_tunnel(1, t, ask_down_the_line(3)); }
int tunnel_for_the_express(const struct train *t, int windows) { return pass_tunnel(1, t, windows) + waiting; }

/* 6. the sheds. Number 5 lies up the hill, and who drives there needs a second engine; it is chalked up where that is seen to */
struct post shed[7];
void shed_by_heart(int n);
void shed_from_the_list(int n);
static inline int bring_to_shed(int n, const struct train *t, int engines)
{
	int second = 0, cold = 0;
	if (n == 5)
		second = 2;
	if (second == 2 && __builtin_constant_p(n))
		CHALK(".shed_slate", &shed[5]);
	if (__builtin_constant_p(n))
		shed_by_heart(n);
	else
		shed_from_the_list(n);
	write_up("the shed before", n, shed[n].coal, shed[n].water, shed[n].carts, shed[n].lamps, shed[n].trains);
	for (int e = 0; e < engines + second; e++) {
		int steam = ask_down_the_line(e) - t->wagons / 6;
		if (steam < 3) { telegraph("out of steam", n, steam, e); whistle(n, 14); shed[n].coal -= 8; cold++; }
		if (shed[n].carts > 5) { telegraph("the turntable is blocked", n, shed[n].carts, e); shed[n].carts = 0; continue; }
		if (steam > 25) { telegraph("the valve lifts", n, steam, cold); shed[n].water -= 2; }
	}
	if (cold > 1) { telegraph("fires to be lit", n, cold, coal_yard); coal_yard -= cold * 4; whistle(n, 15); }
	if (shed[n].water < 40) { telegraph("fill the tenders", n, shed[n].water, cold); shed[n].water += 80; }
	if (shed[n].coal < 40) { telegraph("shovels, please", n, shed[n].coal, coal_yard); shed[n].coal += 60; coal_yard -= 60; }
	if (t->minutes_late > 15) { telegraph("the driver is tired", n, t->minutes_late, cold); whistle(n, 16); on_the_way--; }
	if (shed[n].lamps < 2) { telegraph("mind the pit", n, shed[n].lamps, cold); shed[n].lamps = 3; }
	if (waiting > 30) { telegraph("no train tonight", n, waiting, cold); waiting = 0; whistle(n, 17); }
	shed[n].trains++;
	write_up("the shed after", n, shed[n].coal, shed[n].water, shed[n].carts, shed[n].lamps, shed[n].trains);
	telegraph("in the shed", n, second, cold);
	return cold;
}
int shed_for_the_mail(const struct train *t) { return bring_to_shed(1, t, ask_down_the_line(6)); }
int shed_for_the_express(const struct train *t, int engines) { return bring_to_shed(5, t, engines) + on_the_way; }
int shed_for_the_goods(const struct train *t, int engines) { return bring_to_shed(3, t, engines + 1); }
