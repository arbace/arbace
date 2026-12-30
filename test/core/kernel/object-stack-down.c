/* Memory of a length known only at run time, on the stack itself (doc/core/SPEC.md §15.71): what is called after it stands as much deeper, its bytes hold, and every way out of the function is right.
   A theatre with a trap room: a scene is played as deep below the stage as somebody says. Written from that idea alone, judged with object-stack-down.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-mutant: down-still */
/* c2r-mutant: down-align */
/* c2r-mutant: down-flag */
/* c2r-mutant: down-section */
/* c2r-mutant: down-far */
/* c2r-no-text: c2r_rt::alloca */
typedef unsigned long size;
extern void scene(int who);                    /* notes how deep it is played, and which registers' values its caller held */
extern int draw(void);
extern int tied(const char *rope, int at);
extern void lights(const char *what, int n);
/* the first byte alone is written, by a statement of assembly: what is called afterwards stands deeper */
void lowered(size feet) {
  char *room = __builtin_alloca(feet + 1);
  __asm__ __volatile__("movb $1, %0" : "=m"(*room));
  scene(1);
}
/* only on some evenings is there a rope, as long as it was drawn; the evening goes on either way */
int perhaps(int who, int on) {
  int cast = who * 2;
  if (on) {
    int ells = draw(), spare = ells % 7;
    char *rope = __builtin_alloca(ells + 1);
    rope[ells] = who;
    cast += tied(rope, ells) - who + spare;
  }
  if (who > 90) return -1;
  scene(who);
  cast += who;
  return cast;
}
/* a function that has returned before, one without a value, one whose question has another arm */
long early(int n) {
  if (n < 0) return n;
  char *line = __builtin_alloca(n + 1);
  for (int i = 0; i < n; i++) line[i] = 'a' + i % 26;
  line[n] = 0;
  lights(line, n);
  return n * 10L;
}
int two_ways(int n, int other) {
  int got = 0;
  if (other) { got = 5; lights("other", got); }
  else { int half = n / 2; int *seats = __builtin_alloca(n * sizeof *seats); for (int i = 0; i < n; i++) seats[i] = i * half; got = seats[n - 1]; scene(3); }
  return got + n;
}
/* arrays: the size of one, two of them, one in a block, one of two lengths */
size arrays(int n) {
  int row[n];
  for (int i = 0; i < n; i++) row[i] = i + 1;
  size bytes = sizeof row;
  short more[row[n - 1] + 2];
  more[n + 1] = 7;
  { char tag[n * 3]; tag[0] = 1; bytes += sizeof tag + tag[0]; }
  scene(4);
  for (int i = 0; i < n; i++) bytes += row[i];
  return bytes * 1000 + sizeof more + more[n + 1];
}
int stalls(int n, int m) {
  int house[n][m], sum = 0;
  for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) house[i][j] = i * 10 + j;
  for (int i = 0; i < n; i++) sum += house[i][m - 1];
  return sum + (int)sizeof house[0];
}
/* a local that a pointer leads to before and after, a parameter written after it, a structure as the value */
struct bill { long a, b, c; };
struct bill billed(int n, long owed) {
  int seen = 1; int *at = &seen;
  char *slip = __builtin_alloca(n);
  slip[n - 1] = 9;
  *at += slip[n - 1];
  owed += seen;
  seen = 100;
  scene(5);
  return (struct bill){ owed, *at, n };
}
/* a way out that a label stands at, from before the length and from after it */
int curtain(int n) {
  int r = -7;
  if (n > 50) goto down;
  { char *cloth = __builtin_alloca(n + 1); cloth[n] = 3; if (n == 2) goto down; r = cloth[n]; scene(6); }
  r += 1;
down:
  lights("down", r);
  return r * 2;
}
/* two questions, one inside the other: what follows the inner one runs where only the outer one holds */
int nested(int a, int b) {
  int r = 1;
  if (a) { int k = a * 3; if (b) do { char *deep = __builtin_alloca(b); deep[0] = 2; r += deep[0]; } while (0); r += k; }
  scene(7);
  return r;
}
/* in a section of its own, which nothing it is made of may leave */
__attribute__((section("cellar"))) void deposit(int n) { char *box = __builtin_alloca(n); box[n - 1] = 1; scene(8 + box[n - 1]); lights("box", box[n - 1]); }
/* two in one call; one that never returns; the address it returns to, asked beside */
extern int pack(char *, int, char *);
extern void leave(int) __attribute__((noreturn));
int boxes(int n, int m) { return pack(__builtin_alloca(n), n, __builtin_alloca(m)); }
__attribute__((noreturn)) void gone(int n) { char *bag = __builtin_alloca(n); bag[0] = n; leave(bag[0]); }
__attribute__((noinline)) void *whence(int n) { char *bag = __builtin_alloca(n); bag[0] = 1; scene(10); return bag[0] ? __builtin_return_address(0) : 0; }
/* a length that does something to a local; a handler at the function's own level, which runs after everything */
int counted(int n) { int i = n; char *p = __builtin_alloca(i++ + tied("abc", 1) - 90); p[0] = 4; scene(12); return i * 10 + p[0]; }
static void shut(int *door) { lights("shut", *door); }
int guarded(int n) { int door __attribute__((cleanup(shut))) = n; char row[n]; row[n - 1] = 5; scene(13); door += row[n - 1]; return door; }
/* of that section too, the rest a function of it: many locals before, one led to by a pointer, a value, two lengths, a block, no way back */
__attribute__((section("cellar"))) long cask(int n, long price, const char *name) {
  int full = n - 1; long owed[3] = { 1, 2, price }; struct bill b = { n, 2, 3 }; long *at = &owed[1]; const int fixed = full * 2;
  if (n > 5) { short staves = n * 3; char *hoop = __builtin_alloca(n); hoop[full] = 6; *at += tied(hoop, full) + staves; b.b += fixed; }
  char lid[n + 2]; lid[n] = name[0]; full++;
  scene(14);
  return owed[1] * 1000 + b.b * 100 + b.a + full + lid[n] + (long)sizeof lid + owed[2];
}
__attribute__((noreturn, section("cellar"))) void sealed(int n) { char *bag = __builtin_alloca(n); bag[0] = n; scene(15); leave(bag[0]); }
