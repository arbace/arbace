/* K3 (doc/core/SPEC.md §15.34): asm goto without outputs as Rust's own asm! with a `label` block for each label, no C shim: a jump or a
   no-op the harness turns into the other by the entry beside it, two labels by number and by name, a label before the statement and one
   after it, in a loop, in a switch, in a function whose gotos only the dispatch tier prints, one label named twice, both ways of a condition leaving
   the function. Arbace's own, EPL-1.0. */
/* c2r-text: label { */
/* c2r-no-text: c2r_stmt_ */
/* c2r-mutant: asm-goto-swap */
/* c2r-mutant: asm-goto-fall */
struct key { int hits, on; };
struct key fast = { 0, 0 }, slow = { 0, 1 };

/* A turnout: five bytes that are a no-op while the key is off and a jump to `there` while it is on. Its row in `turnouts` says how far the key, the
   label and the instruction are from the row's own fields */
#define TURNOUT(instruction, k, there) \
  asm goto("7:  " instruction "\n" \
           "    .section turnouts, \"a\", @progbits\n" \
           "8:  .long %c[which] - 8b, %l[" #there "] - (8b + 4), 7b - (8b + 8)\n" \
           "    .previous" \
           : : [which] "i" (k) : : there)

int keyed(int v) {
  int r = v;
  TURNOUT("nopw 1(%%rax)", &fast, quick);
  r = r * 10 + 3;
  goto between;
quick:
  r = r * 7;
between:
  TURNOUT("jmp.d32 %l[longer]", &slow, longer);
  return r + 500;
longer:
  return 0 - r;
}

/* two labels, one before the statement: a loop of gotos; the fall is a third way */
int collatz(int v) {
  int n = 0;
again:
  if (v == 1) return n;
  n++;
  asm goto("testb $1, %b0\n	jnz %l1\n	cmpl $1000, %0; jg %l[big]" : : "r" (v) : "cc" : odd, big);
  v /= 2;
  goto again;
odd:
  v = 3 * v + 1;
  goto again;
big:
  n += 1000;
  v /= 2;
  goto again;
}

/* in a loop's body and a switch's arm: the label inside the loop, the label past it */
int sum(const int *p, int n) {
  int s = 0;
  for (int i = 0; i < n; i++) {
    int x = p[i];
    switch (x & 3) {
    case 0:
      asm goto("cmpl $0, %0; je %l[skip]; cmpl $-4, %0; je %l[out]" : : "m" (p[i]) : "cc" : skip, out);
      s += 100;
      break;
    case 1: s += 1; break;
    default: s += x;
    }
    s += 1000;
  skip:;
  }
  return s;
out:
  return -s;
}

/* a jump into a loop's body: the dispatch tier's */
int tangled(int v) {
  int n = 0;
  asm goto("cmpl $5, %0; jl %l[in]" : : "r" (v) : "cc" : in);
  while (n < 40) {
    n += 2;
in:
    n += v;
    if (n == 33) goto end;
    asm goto("cmpl %1, %0; je %l[end]" : : "r" (n), "r" (v * 7) : "cc" : end);
  }
  n += 5000;
end:
  return n;
}

/* a label's address in the text alone, and the write before the jump: the object changed when the label is reached */
static int cell;
int stored(int v) {
  asm goto("movl %1, %0; testl %1, %1; js %l[neg]" : : "m" (cell), "r" (v) : "cc", "memory" : neg);
  return cell;
neg:
  return cell - 1;
}
int always(void) { asm goto("jmp %l[there]" : : : : there); return 1; there: return 2; }
