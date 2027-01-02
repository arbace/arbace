/* Our own writing, a steamer's crossings: a local that is written, and constants alone, is known where it stands, so what stands behind a question about it is no code when it can't be come to.
 * Nobody defines raise_steam, and nothing makes a call of it an error: gcc leaves it out at -O2. The walk is asked for such a local without an option (walk-asked, "constants").
 * nobj-with: --place-always
 * nobj-no-undef: raise_steam
 * nobj-mutant: ask-constants
 * nobj-mutant: walk-nonsense
 * nobj-mutant-arm64: ask-constants
 */
extern int raise_steam (int);
extern int tide (int);
extern int ring (int);
/* each assignment gives the same */
int oars (int n) { _Bool steam = 0, far = 0; if (tide (n)) { steam = 0; far = 1; } if (n > 3) steam = 2 > 3; if (steam) return raise_steam (n); return far ? ring (n) : n; }
/* a parameter of which nothing is left, and a flag that is set behind it alone, handed on */
static inline __attribute__ ((always_inline)) int cross (int n, _Bool steam) { int r = ring (n); if (!steam) return r + 1; r += raise_steam (n); return r * 2; }
int fare (int n, int steamer) { _Bool steam = 0; steamer &= 2 > 3; if (steamer && tide (n)) { n += 7; steam = 1; } return cross (n, steam); }
/* one that another assignment follows: known up to there */
int berth (int n) { int lamp = 0; if (lamp) raise_steam (1); lamp = 1; int r = ring (lamp); if (!lamp) raise_steam (2); return r + lamp; }
/* constants, and yet not known: by the way that was come, from a loop's second turn on, behind a label */
int ways (int n) { int lamp = 0; if (tide (n)) lamp = 1; if (lamp) return ring (n) + 10; return n; }
int turns (int n) { int r = 0; _Bool moored = 1; for (int i = 0; i < n; i++) { if (moored) r += 100; else r += ring (i); moored = 0; } return r; }
int again (int n) { int r = 0, lamp = 0; back: if (lamp) return r + 1000; r += ring (n); lamp = 1; if (n < 9) goto back; return r; }
int away (int n) { int lamp = 0, *at = &lamp; lamp = 0; *at = tide (n); if (lamp) return ring (n) + 20; return n; }
