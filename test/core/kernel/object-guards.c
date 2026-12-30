/* kernel-survey-1-1226 (doc/core/SPEC.md §15.58): the ways out of the scope of an object with GNU's cleanup, a goto above all: the handler
   runs once on each leaving, the last declared first, and what the jump computes is computed before. The harness prints each taking and
   giving in order, and what is held at the end.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: cleanup-back */
/* c2r-mutant: cleanup-own */
/* c2r-mutant: cleanup-exit */
/* c2r-mutant: cleanup-scope */
struct lock { int held, id; };
extern struct lock a, b, c;
extern void take(struct lock *l), give(struct lock *l);
extern int next(int what), held(void);
/* a stay in a lock: `turns` is what a loop that is only a scope counts */
struct stay { int turns; struct lock *in; };
static void leave(struct stay *s) { give(s->in); }
static struct stay come(struct lock *l) { take(l); return (struct stay) { .turns = 1, .in = l }; }
#define LEFT __attribute__((__cleanup__(leave)))

/* back to before the guard, which stands to the function's end */
int back(int n) {
  int turn = 0;
again:
  turn++;
  if (next(turn) < 0) return -3;
  struct stay g LEFT = come(&a);
  if (next(n) > turn) goto again;
  return turn * 10 + held();
}
/* back over two guards, then over one */
int back_two(int n) {
  int turn = 0;
again:
  turn++;
  struct stay g LEFT = come(&a);
  int mine = next(turn);
  if (mine == 1) goto again;
  struct stay h LEFT = come(&b);
  int more;
  more = next(turn + mine);
  if (turn < n) goto again;
  turn += more;
  return turn * 100 + held();
}
/* back within the scope: the outer guard kept, the inner one given and taken again */
int back_inside(int n) {
  int turn = 0;
  struct stay g LEFT = come(&a);
again:
  turn++;
  { struct stay h LEFT = come(&b); if (turn < n) goto again; next(turn); }
  struct stay k LEFT = come(&c);
  if (turn < n + 2) goto again;
  return turn * 100 + held();
}
/* forward out of one scope, of two, and out of a loop in one */
int ahead(int n) {
  int r = 1;
  {
    struct stay g LEFT = come(&a);
    if (n == 0) goto out;
    r = 2;
    { struct stay h LEFT = come(&b); if (n == 1) goto out; r = 3 + held(); }
    if (n == 2) goto out;
    for (int i = 0; i < 4; i++) { struct stay k LEFT = come(&c); if (i == 1) continue; if (n == 3 && i == 2) goto out; if (i == 3) break; r += next(i); }
    r += 100;
  }
  next(50);
out:
  return r * 100 + held();
}
/* a label for the way out beside the way back, in the guard's scope */
int both(int n) {
  int turn = 0, r;
again:
  turn++;
  struct stay g LEFT = come(&a);
  r = next(turn);
  if (turn == n) goto done;
  if (turn < 3) goto again;
  r = 70;
done:
  next(60 + turn);
  return r * 10 + held();
}
/* a loop's body with a way back in it, a scoped guard with one out of it */
int in_loop(int n) {
  int r = 0;
  for (int i = 0; i < n; i++) {
    int tries = 0;
retry:
    if (next(i) == 9) continue;
    struct stay g LEFT = come(&a);
    if (tries++ < i) goto retry;
    if (i == 2) break;
    r += tries * 10 + held();
  }
  return r;
}
int scoped(int n) {
  int turn = 0;
again:
  for (struct stay s LEFT = come(&a); s.turns; s.turns = 0) {
    if (turn++ < n) goto again;
    for (struct stay s LEFT = come(&b); s.turns; s.turns = 0) { if (turn++ < n + 2) goto again; next(turn); }
  }
  return turn * 10 + held();
}
/* the same by a name no other object of the function has: given at the loop's end, not the function's */
int alone(int n) {
  int r = 0;
  for (struct stay only LEFT = come(&a); only.turns > 0; only.turns--) r = next(n) + held();
  return r * 100 + held();
}
/* a value computed before its scope is left */
int value(int n) { struct stay g LEFT = come(&a); { struct stay h LEFT = come(&b); if (n) return next(held()); } return held(); }
void nothing(int n) {
again:
  if (n-- < 0) return;
  struct stay g LEFT = come(&b);
  if (n) goto again;
  next(n);
}
/* labels that need states: jumped to from before and after, out of a scope whose block is none of them */
int states(int n) {
  int left = n;
  if (n == 5) goto again;
  next(1);
again:
  {
    struct stay g LEFT = come(&a);
    { struct stay h LEFT = come(&b); { struct stay k LEFT = come(&c); if (left-- > 1) goto again; } if (left == 0) goto out; }
retry:
    next(held());
    if (left++ < 1) goto retry;
    if (n == -1) { struct stay h LEFT = come(&b); for (;;) { struct stay k LEFT = come(&c); if (left++ > 3) goto out; } }
  }
  next(3);
out:
  return left * 1000 + held();
}
