/* Our own writing (knative-1226): && and || that a jump alone asks: nested, turned round, as a loop's end, with a call in the middle, beside the same ones as values.
 * nobj-regs: body
 * nobj-mutant: regs-way
 */
extern int seen(int);
int and2(int a, int b) { if (a < b && seen(a)) return 1; return 2; }
int or2(int a, int b) { if (a < b || seen(b)) return 1; return 2; }
int not_and(int a, int b) { if (!(a < b && seen(a))) return 1; return 2; }
int not_or(int a, int b) { if (!(a < b || seen(b))) return 1; return 2; }
int mixed(int a, int b, int c) { if ((a && b) || (c && seen(a))) return 1; if ((a || b) && (c || seen(b))) return 2; return 3; }
int deep(int a, int b, int c) { if (((a > 1 && b > 1) || c > 1) && (((a < 9 || b < 9) && c < 9) || seen(c))) return a; else if (a == b && b == c && seen(4)) return b; return -1; }
int while_and(int n, int m) { int s = 0; while (n > 0 && m > 0 && seen(n)) { s += n * m; n--; m -= 2; } return s; }
int for_or(int n, int m) { int s = 0; for (int i = 0; i < n || i < m; i++) { if (i == 3 || i == 5) continue; if (s > 40 && i > 6) break; s += i; } return s; }
int do_and(int n) { int s = 0; do { s += n; } while (n-- > 2 && s < 30); return s; }
int choice(int a, int b) { return a > 0 && b > 0 ? a + b : a < 0 || b == 7 ? a - b : 5; }
/* the same as values: nothing is left out */
int value(int a, int b) { int r = a < b && seen(a); r = r * 2 + (a > 3 || b > 3); return (a && b) + r; }
int kept(int a, int b) { int r = a > 1 && b > 1; if (r) a += seen(b); return a * 2 + r; }
long pointers(long *p, long n) { long s = 0; while (p && *p && n > 0) { s += *p; p = *p > 5 ? 0 : p + 1; n--; } return s; }
