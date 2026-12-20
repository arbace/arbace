/* Queue 838 (after-tag 59): what C23 6.7.7.3p2 still allows once ci's checker refuses a static VLA: automatic VLAs (an
   array, a typedef's, a structure with one, GNU's), a block-scope static pointer to a VLA (variably modified, no linkage,
   not a VLA), a parameter's VLA, a file-scope array whose size gcc folds (6.6p6 has it no integer constant expression:
   gcc's pedwarn, a warning without -pedantic-errors). Self-checking: status 0 when ci agrees with gcc 15.2, 1..N the first
   check that failed. */
static int ffold[(int)(3.0 + 0.5)];
static int sum (int k, int a[static k]) { int s = 0; for (int i = 0; i < k; i++) s += a[i]; return s; }
static int row (int k, int (*p)[k], int i) { return p[i][k - 1]; }
int
main (void)
{
  int k = 3;
  static int (*bp)[k];
  int v[k];
  typedef int t_t[k];
  t_t w;
  struct sm { int m[k]; int last; } s;
  int g[2][k];
  for (int i = 0; i < k; i++) { v[i] = i + 1; w[i] = 10 * (i + 1); s.m[i] = 100 + i; g[0][i] = i; g[1][i] = 7 + i; }
  s.last = 42;
  bp = &v;
  if (sizeof ffold != 3 * sizeof (int)) return 1;
  if (sizeof v != 3 * sizeof (int) || sizeof w != sizeof v) return 2;
  if ((*bp)[2] != 3) return 3;
  if (sum (k, v) != 6 || sum (k, w) != 60) return 4;
  if (s.m[2] != 102 || s.last != 42) return 5;
  if (row (k, g, 1) != 9) return 6;
  bp = &w;
  if ((*bp)[0] != 10) return 7;
  return 0;
}
