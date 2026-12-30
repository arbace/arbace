/* A callee that isn't written as a name but is the address of one function is called directly, as gcc calls it: what reads tables off the code's calls finds each one. What a
   statement expression does before its value is still done, before the arguments' effects or after them as gcc takes it here, and its static object still stands. Our own writing. */
/* nobj-regs: body */
/* nobj-mutant: callee-pointer */
/* nobj-no-line: call.*\* */
/* nobj-no-line-arm64: blr */
struct pair { long a, b; }; struct wide { long a[5]; };
extern int steps; int step(int); long two(long, long); struct pair both(long); struct wide five(int); void nothing(int); int many(int, ...);
/* a bell at every door: the line it hangs at and the word on it stand in a section of their own, each ring is counted */
struct bell { const char *says; unsigned line; }; static int rings;
#define RUNG(who) ({ static const struct bell hung __attribute__((__section__(".bells"), __used__)) = { .line = __LINE__, .says = "ring for " #who }; rings++; &*who; })
int plain(int x) { return (&step)(x) + (*&step)(x + 1) + (*step)(x + 2) + (**&step)(x + 3); }
int through(int x) { long n = RUNG(two)(4, x); return RUNG(step)(x) + n; }
int does(int x) { return ({ steps += 100; { static int own; own++; steps += own; } &step; })(x); }
long inner(int x) { return ({ int y = x * 2; steps += y; step; })(x) + ({ &step; })(x); }
long pairs(long x) { struct pair p = RUNG(both)(x), q; q = (&both)(p.b); return p.a * 1000 + q.b; }
long fives(int x) { struct wide w = RUNG(five)(x); return w.a[0] + (&five)(x + 1).a[4]; }
void none(int x) { RUNG(nothing)(x); if (x) (&nothing)(x + 1); }
int some(int x) { int n = RUNG(many)(2, x, (long) x * 3) + (x ? RUNG(step)(x) : 7); return n + rings * 1000; }
/* who works on which day: the rows of a section of their own hold a function's place as a place of no type */
struct shift { int day; const void *who; };
int shifts(const void *who) {
  static const struct shift plan[] __attribute__((__section__(".plan"), __used__)) = { { 1, (const void *) step }, { 2, &many }, { .who = (const void *) &step, .day = 4 } };
  int days = 0;
  for (int i = 0; i < 3; i++) if (plan[i].who == who) days += plan[i].day;
  return days; }
