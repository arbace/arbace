/* K3 (doc/core/SPEC.md §15.34): asm goto that gives values in registers or as a flag, or that takes rbx: Rust's asm! has no output beside a
   `label`, so every way out stores the values itself, the end and a stub for each label. The values are read on the label's way too, as gcc
   gives them there. One row of a table names a stub: the harness's handler of a division by nothing goes there. Arbace's own, EPL-1.0. */
/* c2r-text: label { */
/* c2r-text: &raw mut c2r_o */
/* c2r-no-text: c2r_stmt_ */
/* c2r-no-undef: c2r_stmt_ */
/* c2r-text: fn exchanged( */
/* c2r-mutant: asm-goto-out */
/* c2r-mutant: asm-goto-swap */
/* c2r-mutant: asm-rbx */

int first_of(const int *p) {
  int v;
  asm goto("movl %[from], %[got]; testl %[got], %[got]; js %l[negative]" : [got] "=r" (v) : [from] "m" (*p) : "cc" : negative);
  return v;
negative:
  return v - 1000;
}

/* coins shared out among heads, what is left beside: where there are no heads the division traps, and its row, which has the instruction's
   place and length, says where to go on. Nothing was divided there: all the coins, and none left */
int shared_out(unsigned coins, const unsigned *heads, unsigned *left) {
  unsigned each = coins, rest = 0;
  asm goto("1:	divl %[heads]\n2:\n.pushsection goto_rows,\"a\"\n.balign 4\n.long 2b - 1b, %l[nobody] - ., 1b - .\n.popsection" : "+a" (each), "+d" (rest) : [heads] "m" (*heads) : : nobody);
  *left = rest;
  return each;
nobody:
  *left = rest + 1000;
  return -(int)each;
}

int replace(int *p, int old, int new) {
  asm goto("lock; cmpxchgl %[new], %[at]; jne %l[lost]" : [old] "+a" (old), [at] "+m" (*p) : [new] "r" (new) : "memory", "cc" : lost);
  return old;
lost:
  return -old;
}

int order(int a, int b, unsigned char *low, unsigned short *word) {
  _Bool less;
  asm goto("movb %b[a], %[low]; movw %w[b], %[word]; cmpl %[b], %[a]; jg %l[big]; je %l[same]"
           : "=@ccl" (less), [low] "=&q" (*low), [word] "=&r" (*word) : [a] "q" (a), [b] "r" (b) : : big, same);
  return less;
big:
  return 10 + less + *low;
same:
  return 20 + less + *word;
}

/* rbx, an output, and one the text alone uses: neither may be lost to the code around */
int exchanged(int v, long *keep) {
  int r;
  asm goto("movl %[v], %%ebx; addl $1, %%ebx; cmpl $5, %%ebx; je %l[five]" : "=b" (r) : [v] "r" (v) : "cc" : five);
  *keep += r;
  asm goto("movl %[v], %%ebx; testl %%ebx, %%ebx; js %l[five]" : : [v] "r" (v) : "rbx", "cc" : five);
  return r;
five:
  return r * 100 + (int)*keep;
}

int search(const int *p, int n) {
  int i, v, s = 0;
  for (i = 0; i < n; i++) {
    asm goto("movl (%[p],%q[i],4), %[got]; cmpl $7, %[got]; je %l[found]; jg %l[skip]" : [got] "=&r" (v) : [p] "r" (p), [i] "r" ((long)i) : "cc" : found, skip);
    s += v;
    continue;
skip:
    s -= v;
  }
  return s;
found:
  return 1000 * i + v;
}
