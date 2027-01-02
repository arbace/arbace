/* A statement expression that gives a value and jumps meanwhile, in an ordinary executable (doc/core/BACKEND-PILOT.md §29): a `switch` with its cases inside it, a `goto` within it, out of it and
   back in front of it, a `return` from it, a `break` and a `continue` of the loop around it, as an operand, an argument, a condition, a loop's step, and of the classes double and long double.
   A shunting yard. Its output is shunts.out, gcc 15.2's (arm64) at -O0 and -O2. Before, each was refused by name: "no label :C16", "control out of a value region". Built without musl
   (CI_NO_MUSL=1 bin/ci nodes). Arbace's own. */
static void say (const char *what, long v)
{
  char b[40], d[20];
  int k = 0, n = 0, neg = v < 0;
  while (*what) b[k++] = *what++;
  b[k++] = ' ';
  if (neg) b[k++] = '-', v = -v;
  do d[n++] = '0' + v % 10; while (v /= 10);
  while (n) b[k++] = d[--n];
  b[k++] = '\n';
  __syscall3 (1, 1, (long) b, k);
}

static int couplings;
static int couple (int n) { couplings++; return n; }
static int plate (int track, int wagon) { return track * 100 + wagon; }

/* the track of a wagon by its load, an operand between two others */
static int track (int load) { return load * 2 + ({ int t; switch (load) { case 1: t = 10; break; case 2: t = 20; /* and on */ case 3: t = 30; break; default: t = -1; } t; }) - load; }
/* both of a call's arguments */
static int both (int load) { return plate (({ int t; switch (load) { case 2: t = 7; break; default: t = 8; } t; }), ({ int t; switch (load + 1) { case 2: t = 5; break; default: t = 6; } t; })); }
/* the loop around it is left, or goes on with the next wagon, a sum half made */
static int until (int buffer) { int s = 0; for (int i = 0; i < 9; i++) s += couple (i) + ({ if (i == buffer) break; i * 2; }); return s; }
static int without (int third) { int s = 0; for (int i = 0; i < 9; i++) s += couple (i) + ({ if (i % 3 == third) continue; i * 2; }); return s; }
/* a case leaves the function, or the inner loop, from within an argument */
static int hump (int load)
{
  return plate (load, ({
    int z = 0;
    for (int i = 0; i < 4; i++)
      z += plate (i, ({ int y; switch (i ^ load) { case 0: y = 1; break; case 1: continue; case 2: return -z; default: y = 9; } y; }));
    z; }));
}
/* a range of cases, a goto out to the function's end, and one in a condition's second half */
static long weigh (long load)
{
  return (load + 3) * ({ long y = 1; switch (load) { case 0 ... 2: y = 5; break; case 9: goto scales; } y + load; })
    - (load > 1 && ({ int q = 0; switch (load) { case 4: q = 1; } q; }) ? 1 : 2);
scales:
  return 4242;
}
/* back in front of the statement it stands in, and to a label of its own */
static int again (int times) { int n = 0; once_more: n++; return n * 10 + ({ if (n < times) goto once_more; n; }); }
static int within (int load) { return load + ({ int z = 0; if (load == 3) goto coupled; z = 5; coupled: z++; next: z += 2; if (z < load) goto next; z; }); }
/* a loop's condition and its step */
static int shift (int wagons)
{
  int n = 0;
  while (({ int stop = 0; switch (n) { case 5: stop = 1; break; } !stop && n < wagons; })) n++;
  for (int i = 0; i < 20; i += ({ int u = 1; switch (i) { case 3: u = 5; } u; })) n += i;
  return n;
}
/* a switch within a switch's arm */
static int points (int load)
{
  switch (load) {
    case 1: return ({ int t; switch (load + 1) { case 2: t = 3; break; default: t = 4; } t; });
    default: return ({ switch (load) { case 6: goto six; } load; }) + 1;
  }
six:
  return 66;
}
/* the other two classes of values */
static double steam (int load) { return load * 1.5 + ({ double p = 0.25; switch (load) { case 1: p = 7.5; break; case 2: return 0.125; } p; }); }
static long double water (int load) { return load + ({ long double p = 0.5L; switch (load) { case 3: p = 2.5L; } p; }); }

int main (void)
{
  for (int i = 0; i < 10; i++) {
    say ("wagon", i);
    say (" track", track (i)); say (" both", both (i)); say (" until", until (i)); say (" without", without (i)); say (" hump", hump (i)); say (" weigh", weigh (i));
    say (" again", again (i)); say (" within", within (i)); say (" shift", shift (i)); say (" points", points (i));
    say (" steam", (long) (steam (i) * 8)); say (" water", (long) (water (i) * 8));
  }
  say ("couplings", couplings);
  return 0;
}
