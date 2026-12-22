/* K3's c2r, the kernel profile has no heap (queue 817's review, M3; doc/core/SPEC.md §15.1): a TU's variable length array and
   its alloca, refused c2r-vla by name in the function using one, never an error. A one-dimensional VLA parameter (tu_param)
   needs none. Its harness: c2r-tu-heap.main.c. Expected: refused c2r-vla.
   c2r-refused: c2r-vla
   Arbace's own, EPL-1.0. */
int tu_vla(int n) {
  int a[n];
  for (int i = 0; i < n; i++) a[i] = i;
  return a[n - 1];
}

int tu_alloca(int n) {
  char *p = __builtin_alloca(n);
  p[0] = 3;
  return p[0];
}

int tu_param(int n, int a[n]) { return a[n - 1] + (int)sizeof(a); }
