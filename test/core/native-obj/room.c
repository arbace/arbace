/* Our own writing (knative-1226): room on the stack asked for as the function runs, alloca and arrays of a length known then.
 * nobj-mutant: alloca-still
 * nobj-mutant-arm64: alloca-left
 */
typedef unsigned long ul;
extern void fill(char *, ul, int), show(const char *, ul); extern int nine(int, int, int, int, int, int, int, int, int, ul);
int pair(ul n, ul m) { char *a = __builtin_alloca(n), *b = __builtin_alloca(m); fill(a, n, 'a'); fill(b, m, 'b'); show(a, n); show(b, m); return a - b >= (long) m; }
/* a heap of so many grains, sixteen to a scoop, that moves the frame before a call; and room asked for after it, which stands on an even place all the same */
int heaped(ul grains, int x) {
  if (x % 2) { volatile char *heap = __builtin_alloca((grains % 47 + 1) * 16); heap[grains % 16] = x; }
  int k = nine(8, 7, 6, 5, 4, 3, 2, 1, x, grains); return (ul) __builtin_alloca(3) % 16 ? -1 : k * 3; }
int rows(int n) { int s = 0; for (int i = 1; i <= n; i++) { int v[i]; for (int j = 0; j < i; j++) v[j] = i * j; for (int j = 0; j < i; j++) s += v[j]; } return s; }
static __attribute__((noinline)) int deep(int n) { char *p = __builtin_alloca(16 * n + 1); fill(p, 16 * n + 1, '0' + n); int r = n ? deep(n - 1) : 0; return r * 3 + p[16 * n]; }
int nest(int n) { return deep(n); }
/* registers the caller keeps, over it */
long held(long a, long b, long c, ul n) { long s = a; for (int i = 0; i < 3; i++) { char *p = __builtin_alloca(n); fill(p, n, 'h'); s = s * 3 + b - c + p[n - 1]; } return s + a * b * c; }
