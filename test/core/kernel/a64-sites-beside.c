/* The work of a question is counted for its own unit (doc/core/SPEC.md §15.55), however many others are read beside it, each by a thread: under the control's bound of 200 steps this one is decided, by a little,
   and eight copies of it raised at once by four threads have to be decided too, each. A jug is filled by sums that gcc knows and by one of the running program's, and none is more than it holds; gcc drops the
   assertion (15.2, -O1 and -O2). Arbace's own, EPL-1.0. */
/* c2r-beside: sites-tired 8 4 */
void spilled(void) __attribute__((__error__("more than the jug holds")));
int pour(int);
static int jug(int cups, int hot) { if (__builtin_constant_p(cups) && cups * 3 > 90) spilled(); return pour(cups) - pour(hot); }
static int tray(int few, int more, int hot) { return jug(few + more, hot); }
static int pot(int few, int more, int hot) { return jug(few * 2 - more, hot); }
int breakfast(int n) { return tray(4, 1, n) + pot(4, 1, n) + tray(5, 2, n) + pot(5, 2, n) + tray(6, 3, n) + pot(6, 3, n); }
int tea(int n) { return tray(n, 1, n) + tray(8, 1, n) + pot(8, 1, n) + tray(9, 2, n) + pot(9, 2, n); }
int lunch(int n) { return tray(10, 3, n) + pot(10, 3, n) + tray(11, 4, n) + pot(11, 4, n); }
int supper(int n) { return tray(7, 2, n) + pot(7, 2, n) + tray(3, 1, n) + pot(3, 1, n); }
int night(int n) { return tray(1, 1, n) + pot(1, 1, n) + tray(6, 1, n) + pot(6, 1, n); }
