/* K3 (doc/core/SPEC.md §15.20): the uses of a weak name the unit doesn't define that c2r has no form of, refused by name, with the function that
   uses it. Arbace's own, EPL-1.0. */
/* c2r-refused: tells: a call of the variadic function report, weak and not defined here */
/* c2r-refused: ends: a call of the function leave, weak and not defined here, of no prototype or that never returns */
/* c2r-refused: other: a weak reference to second_name, which the unit does not define */
/* c2r-printed: fine */
extern void report(const char *, ...) __attribute__((weak));
extern void leave(int) __attribute__((weak, noreturn));
static int second_name(int) __attribute__((weakref("first_name")));
int tells(int v) { if (report) report("%d", v); return v; }
void ends(int v) { if (leave) leave(v); }
int other(int v) { return second_name ? second_name(v) : v; }
int fine(void) { return report != 0; }
