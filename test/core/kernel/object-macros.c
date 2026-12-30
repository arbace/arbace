/* K3-S7's road to the boot (doc/core/SPEC.md §15.20): what macros write around the language: a loop
   whose step is a jump to a label of its own body, which leaves the loop; a statement expression with a label of its own, twice in a function; a
   lock's return address given to a parameter nothing reads; a _Bool updated; a parameter named as an object another unit
   defines; a conditional of constants under an operator.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-macros.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: step-break */
/* c2r-mutant: local-labels */
/* c2r-no-text: naked_asm */
/* c2r-mutant: frame-dead */
/* c2r-mutant: bool-update */
/* c2r-mutant: shadow-extern */
/* c2r-mutant: cond-lit */
extern void trace(int);
extern int settings;

/* parts of 3 and more are given once each: the inner loops' steps give up, so none has a second round; each step's label stands at
   the end of its own body, behind a continue */
int given(int n) {
  int sum = 0;
  for (int i = 0; i < n; i++) {
    for (int part = i * 3; part > 2; ({ goto spent; })) {
      if (part == 6) continue;
      for (trace(part); sum < 9; ({ goto small; })) {
        sum += 2;
        continue;
small:
        break;
      }
      if (part == 12) break;
      sum += part;
      if (part > 14) return -sum;
      continue;
spent:
      break;
    }
    sum++;
  }
  return sum;
}

/* the one form of such a loop c2r makes a plain one of (step-break): the label's break stands apart from what the turn does */
int paid(int purse, int price) {
  int sum = price;
  for (int left = purse - price; left > 0; ({ goto once; }))
    if (0) { once: break; }
    else {
      sum += left * 3;
      if (left % 4 == 1) continue;
      left /= 2;
      sum += left;
    }
  return sum;
}

/* how many times it was asked, and a hundred if that helped: the answer is chosen before the label, the value made after it */
#define TRIES(what, most) ({ __label__ over; int n_ = 0, won_ = 1; do { n_++; if (what) goto over; } while (n_ < (most)); won_ = 0; over: won_ * 100 + n_; })
static int asked;
static int ready(int after) { return ++asked > after; }
int tries(int a, int most) {
  asked = 0;
  int first = TRIES(ready(a), most), second = TRIES(ready(a + 4), 3);
  return first * 1000 + second;
}

static int locked(int *p, unsigned long ip) { return (*p)++; }
int try_lock(int *p) { return locked(p, (unsigned long)__builtin_return_address(0)) == 0; }

struct flags { _Bool any; };
int flagged(int a, int b) {
  struct flags f = { 0 };
  _Bool all = 1;
  f.any |= a & 6;
  all &= b;
  all ^= 2;
  f.any += a;
  return f.any * 10 + all;
}

int configure(int settings) { return settings + 1; }
int configured(void) { return configure(settings); }

/* a size that is a statement's constant conditional, then arithmetic on it */
#define SIZE() ({ int big = sizeof(long) > 4; big; }) ? 1021UL : 23UL
unsigned long room(unsigned long used) { return (SIZE()) - 21 - used; }
unsigned long pick(int v) { return (v ? v > 9 ? 5UL : 6UL : 7UL) * 3; }
unsigned mask(int v) { return v ? 0 : (sizeof(long) - 9) / 1; }
unsigned low(int v) { return v ? 1UL : 18446744073709551615UL; }
