/* A loop's label only where a jump needs it (doc/core/SPEC.md §15.48, rule 9): a jump out of an inner loop, and one across a labelled block,
   keep it.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-plain-labels.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: plain-label */
/* c2r-text: break; */
/* c2r-text: continue; */
/* c2r-text: continue ' */
int single(int n) { int r = 0; for (int i = 0; ; i++) { if (i > n) break; if (i & 1) continue; r += i; } while (r > 10) { r -= 3; if (r == 12) break; } return r; }
int leaves(int n) {
  int r = 0;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) { if (j == 3) goto next; if (i * j == 8) goto done; r += i + j; }
    r += 100;
  next:
    r += 1;
  }
done:
  return r;
}
int across(int n) {
  int r = 0;
  while (n-- > 0) {
    if (n == 7) continue;
    do { if (n == 4) break; r += n; if (n == 2) goto skip; r *= 2; } while (r < 0);
    if (n == 5) continue;
    r += 7;
  skip:
    if (r > 500) break;
  }
  return r;
}
int inside(int n) {
  int r = 0;
  for (int i = 0; i < 6; i++) {
    switch (n) { case 0: continue; case 1: r += 1; break; case 2: r += 2; if (i == 3) continue; default: r += 5; }
    r *= 2;
    if (r > 90) break;
  }
  return r;
}
int retried(int n) {
  int r, tries = 0;
again:
  r = tries;
  for (int i = 0; i < n; i++) { r += i; if (r >= 3 && tries < 3) { tries++; goto again; } r *= 2; }
  return r * 10 + tries;
}
