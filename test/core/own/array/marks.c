long sum(const long *xs, long n) {
  long s = 0;
  for (long i = 0; i < n; i++) s += xs[i];
  return s;
}
void sort(int *xs, int n) {
  for (int i = 1; i < n; i++)
    for (int j = i; j > 0 && xs[j - 1] > xs[j]; j--) { int t = xs[j]; xs[j] = xs[j - 1]; xs[j - 1] = t; }
}
void halve(double *xs, int n) { while (n--) xs[n] /= 2; }
