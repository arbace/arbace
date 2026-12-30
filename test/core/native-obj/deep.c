/* Our own writing (knative-1226): an expression deeper than the registers a function may change, in one that calls back into gcc's.
 * nobj-mutant: no-save:nowhere
 */
long part(long k);
long deep(const long *a) {
  return a[0] + (a[1] * (a[2] - (a[3] ^ (a[4] + (a[5] * (a[6] - (a[7] | (a[8] + (a[9] ^ (a[10] - a[11] * a[12]))))))))));
}
/* (the shape of a table read by a digit of a byte: three values held under a comparison of two reads) */
int deep_mixed(const unsigned char *b, const char *hex, long n, long k) {
  int s = 0; for (long i = 0; i < n; i++) s += (hex[b[i] >> 4] ^ hex[b[(i + k) % n] & 15]) + (b[i] / (hex[k] | 1)) * ((hex[i] < b[k]) - (b[i] << (hex[b[k] & 7] & 3))) - (i * (b[i] % (n + (b[k] ^ hex[i & 7]))));
  return s;
}
long deep_twice(const long *a, long k) { long d = deep(a); return d + part(k) - (a[0] ^ (a[1] + (a[2] * (a[3] - (a[4] ^ (a[5] + (a[6] * (a[7] - a[8])))))))); }
