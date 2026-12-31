/* A question of many readings is given up past a number of steps (doc/core/SPEC.md §15.55), here 200 of them: whoever asks for a sheet of paper tells how wide it is, each by another sum, one by a number
   of the running program's, and the desk behind them all takes no more than 64. gcc knows each sum but that one and drops the assertion (15.2, -O1 and -O2), and so does c2r. Given up, it is not decided,
   by name, and never taken for one that holds: the function is not printed, and c2r says of the unit whose question it was. Arbace's own, EPL-1.0. */
/* c2r-mutant-refused: sites-tired an assertion c2r cannot decide: its condition depends on __builtin_constant_p's answer, past the bound on steps */
/* c2r-mutant-refused: sites-tired past the bound on steps, so taken as not known: desk */
void too_wide(void) __attribute__((__error__("no desk is as wide")));
int cut(int);
static int desk(int wide, int high) { if (__builtin_constant_p(wide) && wide * 2 > 128) too_wide(); return cut(wide) + cut(high); }
static int sheet(int half, int more, int high) { return desk(half + more, high); }
static int scrap(int half, int more, int high) { return desk(half * 2 - more, high); }
int notes(int n) { return sheet(8, 3, n) + scrap(8, 3, n) + sheet(9, 4, n) + scrap(9, 4, n) + sheet(10, 5, n) + scrap(10, 5, n) + sheet(11, 6, n) + scrap(11, 6, n); }
int maps(int n) { return sheet(20, 1, n) + scrap(20, 1, n) + sheet(21, 2, n) + scrap(21, 2, n) + sheet(22, 3, n) + scrap(22, 3, n) + sheet(23, 4, n) + scrap(23, 4, n); }
int cards(int n) { return sheet(2, 1, n) + scrap(2, 1, n) + sheet(3, 1, n) + scrap(3, 1, n) + sheet(4, 1, n) + scrap(4, 1, n) + sheet(5, 1, n) + scrap(5, 1, n); }
int rolls(int n) { return sheet(12, 1, n) + scrap(12, 1, n) + sheet(13, 5, n) + scrap(13, 5, n); }
int charts(int n) { return sheet(24, 3, n) + scrap(24, 3, n) + sheet(25, 9, n) + scrap(25, 9, n); }
int labels(int n) { return sheet(1, 1, n) + scrap(1, 1, n) + sheet(6, 2, n) + scrap(6, 2, n); }
int tickets(int n) { return sheet(7, 5, n) + scrap(7, 5, n) + sheet(15, 6, n) + scrap(15, 6, n); }
int walls(int n) { return sheet(n, 1, n); }
