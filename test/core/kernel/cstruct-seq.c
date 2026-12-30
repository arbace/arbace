/* C's sequence points in the structured dialect (doc/core/SPEC.md §11.2, §11.5; cstruct-seq-1222 and its review): every
   operator C sequences (&&, ||, ?:, GNU's ?:, the comma, a call) inside the expressions the raise makes operations of,
   judged by bin/core-kernel cstruct-sample (the "cstruct-seq.c" rows; the review's program, line for line, then the cast).
   The calls in sizeof(int[f(1)]) (line 25) and in the cast to a pointer to a VLA type (line 31) are operations, in the query's
   region and the cast's. One call the raise keeps as data, C evaluating it: the size below a pointer in
   sizeof(int (*[b])[f(8)]) (line 32, its b an operation), counted by arbace.kernel.cstruct/evaluated-leaves. The control
   comma-hoist (the comma's first region hoisted before it as an operand) is refused by the judge's step 6 alone. */
int g, h;
int f(int x) { g += x; return g; }
int k(void) { return h++; }
int two(int a, int b) { return a - b; }
int (*fp)(int) = f;
int main(void) {
  int a = 1, b = 2, i, j, s = 0;
  int x = a && f(b);
  int y = (a || k()) ? f(1) : k();
  for (i = 0, j = 3; i < j; i++, j--) s += i;
  s += f(a) + k();
  g += f(k());
  s += two(f(1), k());
  int z = ({ int t = f(2); t + 1; });
  int n = a + 2;
  int vla[n + f(0)];
  s += sizeof vla;
  s += sizeof(int[f(1)]);
  s += a ?: k();
  s += fp(a);
  s += (a, b, f(3));
  switch (f(4)) { case 0: s++; break; default: s--; }
  if (f(5)) s++;
  void *pv = (int (*)[f(7)])0;
  s += sizeof(int (*[b])[f(8)]) == 16;
  return (s + x + y + z) & 63;
}
