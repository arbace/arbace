/* Values that live one after another, in loops of their own: one that crosses no call needs no register a function gives back, and of those that do two that never live together share
   one. What lives together is kept apart, on the ways round a loop and past one left early too. Our own writing: a rope maker's accounts. */
/* nobj-with: --regs body --peep all */
/* nobj-mutant: peep-life-over */
/* nobj-bytes: spin 490 */
/* nobj-bytes-arm64: spin 500 */
int next(int); extern int seen;
struct rope { int len, strands, twist, sold; };
/* loops without a call beside one with */
int spin(struct rope *r, int n) {
  int longest = 0, twists = 0, best = -1;
  for (int i = 0; i < n; i++) { int l = r[i].len * r[i].strands, t = r[i].twist ^ l; if (l > longest) { longest = l; best = i; } twists += t & 15; }
  for (int i = 0; i < n; i++) { int w = r[i].twist + twists, v = w * 3 - i; if (v & 1) continue; r[i].twist = v >> 1; twists -= w & 3; }
  for (int i = best; i >= 0; i--) { longest += next(i); if (longest > 900) break; }
  for (int i = 0; i < n; i++) { int d = r[i].len - i, e = d * d + twists; r[i].sold ^= e & 7; twists = e % 31; }
  return longest * 2 + twists;
}
/* one loop with calls after another, each with values of its own */
int sell(struct rope *r, int n) {
  int sum = 0;
  for (int i = 0; i < n; i++) { int price = next(r[i].len), cut = next(price); sum += price * 2 - cut + next(cut); }
  for (int i = 0; i < n; i++) { int rest = next(i) + r[i].sold, back = next(rest); if (back < 9) break; r[i].sold = rest - next(back) + back; }
  for (int i = n; i-- > 0;) { int a = next(sum), b = next(a) ^ a; sum += next(b) + a * b; }
  return sum;
}
/* all at once: none may share */
long tie(long a, long b, long c) {
  long d = a + next(1), e = b ^ next(2), f = c - next(3), g = d * e, h = f + g;
  for (int i = 0; i < 3; i++) { long k = next((int) (h & 63)) + d; d = e + next(4); e = f ^ k; f = g - next(5); g = h + d; h = k + e * next(6); }
  return d + 3 * e + 5 * f + 7 * g + 11 * h;
}
