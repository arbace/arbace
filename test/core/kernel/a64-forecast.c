/* Where the forward reading says nothing, gcc's object may (doc/core/SPEC.md §15.55): two functions of GNU's attribute `warning`, each asked for in an always_inline function. A log keeps the wind of the hour. `gale` launches a second kite only where the wind is above the limit, so gcc 15.2 knows the answer to what `launch` asks and keeps the call: the
   object names `too_windy`. The line is `launch`'s, whose text has the call: none of the object's places lies in it, for gcc took it into `gale`, and one is there in all. Nobody makes the call of `becalmed`: the object doesn't name it: a trap in `reel`, and no line. The mutant gives `launch` the number of all. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow -w */
/* c2r-gcc-object: a64-forecast.o */
/* c2r-accepted: launch too_windy told 0 1 */
/* c2r-says: ok, told: 1 function calls 1 warning function gcc kept; 1 trap where a call of assertions would stand */
/* c2r-mutant: told-number */
void too_windy(void) __attribute__((__warning__("the line may break")));
void becalmed(void) __attribute__((__warning__("it will not fly")));
struct log { int hours; int wind; };
int climb(const struct log *, int line);
static inline __attribute__((__always_inline__)) int launch(const struct log *log, int limit)
{
	if (__builtin_constant_p(log->wind > limit)) too_windy();
	return climb(log, limit / 2);
}
static inline __attribute__((__always_inline__)) int reel(const struct log *log, int line)
{
	if (__builtin_constant_p(line) && line < 1) becalmed();
	return climb(log, line - 1);
}
int gale(const struct log *log, int limit) { return log->wind > limit ? launch(log, limit) : 0; }
int breeze(const struct log *log, int limit) { return launch(log, limit); }
int drift(const struct log *log, int line) { return reel(log, line); }
int land(const struct log *log) { return reel(log, 40); }
