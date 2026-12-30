/* Our own writing (knative-1226): statements that leave a statement expression, or stay in it, by a jump. */
int next(int *); int add3(int, int, int);
/* a bus along its road, a letter for each place: how far from `from` it first may halt, at a stop, or beside one of the people waved for it; through a
   tunnel it goes to the mouth without a look. Two loops that jump to one label at the end, which the second reaches by itself too */
int halt(const char *road, const char *waves, int from) {
  return 2 * ({
    int at = from;
    do {
      if (road[at] == 'S') goto halted;
      for (const char *w = waves; *w; w++) if (*w == road[at]) { at += 100; goto halted; }
      while (road[at] == '=') at++;
    } while (road[at] && road[++at]);
    at = -1;
    halted: at - from; }) + 1; }
/* out of it, the arguments to its left made already */
int out(int *c, int k) { int r = add3(next(c), ({ if (k > 3) goto big; k * 2; }), next(c)); return r; big: return -*c; }
int back(int *c, int k) { return 1000 + add3(next(c), next(c) * ({ if (k & 1) return *c; k; }), k ? ({ if (k == 6) return -6; 1; }) : 2); }
/* the loop around it */
int loops(const int *v, int n) {
  int s = 0; for (int i = 0; i < n; i++) { s = s * 2 + ({ if (v[i] < 0) continue; if (v[i] == 99) break; v[i]; }); s += v[i] && ({ if (v[i] == 5) continue; v[i] & 1; }); }
  return s; }
int turns(int k) { int n = 0; again: n += ({ if (k-- > 0) goto again; 7; }) + n; return n * 10 + k; }
struct pair { long a, b; }; struct pair made(int k) { struct pair p = ({ if (!k) return (struct pair) { -1, -2 }; (struct pair) { k, k + 1 }; }); p.b *= 2; return p; }
