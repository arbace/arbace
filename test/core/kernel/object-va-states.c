/* A va_list copied in one state of a function whose labels are jumped to forward and backward, and read in the next ones (doc/core/SPEC.md §15.3's variadics): rustc sees each state alone, so the VaList has a value from its declaration on, a clone that the copy replaces.
   `tally` is handed the list, `sums` is variadic itself. Judged with object-va-states.main.c. Arbace's own, EPL-1.0. */
/* c2r-printed: sums tally take twice_over */
/* c2r-mutant: va-state */
typedef __builtin_va_list list;
int twice_over(int);
int take(list *from) { return __builtin_va_arg(*from, int); }
int tally(int n, list given) {
  list own; int left = 0, sum = 0, turns = 0;
  if (n < 0) { n = -n; goto again; }
  if (n == 0) goto read;
  sum = 100;
again:
  __builtin_va_copy(own, given);
  left = n;
read:
  for (; left > 0; left--) { int k = take(&own); if (k == 0) continue; sum += k * left; }
  if (n) __builtin_va_end(own);
  if (++turns < 3 && sum < 200) goto again;
  return sum * 10 + turns;
}
int sums(int n, ...) {
  list own; int i = 0, sum = 0, turns = 0;
  if (n > 3) { sum = 7; goto again; }
  if (n == 0) goto read;
  sum = 1;
again:
  __builtin_va_start(own, n);
  i = 0;
read:
  for (; i < n; i++) sum += __builtin_va_arg(own, int);
  if (n) __builtin_va_end(own);
  if (++turns < 2) goto again;
  return sum;
}
int twice_over(int n) { return sums(4, n, 1, 2, 3) + sums(2, n, n); }
