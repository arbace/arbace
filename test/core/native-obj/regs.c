/* Our own writing (knative-1226): what the register allocator (--regs) keeps in registers, across all that reads or changes them.
 * nobj-regs: block
 * nobj-regs: loop
 * nobj-regs: body
 * nobj-mutant: regs-no-call-store
 * nobj-mutant: regs-no-load
 * nobj-mutant: regs-call-past
 * nobj-mutant: regs-kept-any
 * nobj-mutant: regs-share
 * nobj-mutant: regs-jump
 * nobj-mutant: regs-cc
 * nobj-mutant: no-save
 * nobj-mutant: regs-cell
 * nobj-mutant: regs-fuse-far:nowhere
 * nobj-mutant: regs-retarget-any
 * nobj-mutant: regs-own-past:nowhere
 * nobj-mutant: regs-alias:nowhere
 * nobj-mutant: regs-no-store:nowhere
 * nobj-mutant: regs-no-reload:nowhere
 * nobj-mutant: regs-edge:nowhere
 * nobj-mutant: regs-no-leaf:nowhere
 * nobj-mutant-arm64: regs-kept-any:nowhere
 * nobj-mutant-arm64: regs-cell:nowhere
 */
struct two { long a, b; };
extern int seen(int);
extern struct two pair(int, struct two);
extern int row[8];
/* a call seldom made: what it is given, what it gives back, what lives over it */
int seldom(int n) { int s = 1; for (int i = 0; i < n; i++) { s = (s & 0xfffff) * 3 + i; s ^= s >> 2; s += i * s; s -= i; if (i == 3) s += seen(s); } return s; }
/* more variables than registers, a call among them */
long crowd(int n) { long a = 1, b = 2, c = 3, d = 4, e = 5, f = 6, g = 7; for (int i = 0; i < n; i++) { a += b ^ i; b += c * 3; c ^= d + a; d += e; e -= f; f += g ^ a; g += i; if (i % 5 == 4) a += seen(b); } return a + 3 * b + 5 * c + 7 * d + 11 * e + 13 * f + 17 * g; }
#ifdef __aarch64__
#define taking(s, t) asm volatile("mov x22, #-1\n mov x23, #-1\n mov x27, #-1\n add %w0, %w0, %w1" : "+r"(s) : "r"(t) : "x22", "x23", "x27")
#else
#define taking(s, t) asm volatile("movl $-1, %%ebx; movl $-1, %%r12d; addl %k1, %k0" : "+r"(s) : "r"(t) : "rbx", "r12", "cc")
#endif
/* loops in loops left from inside a value; an asm statement that takes registers of the loop's */
int walk(const int *a, int n, int k) { int s = 0, i, j, t = k;
  for (i = 0; i < n; i++) { for (j = 0; j < i; j++) { s += ({ int x = a[j]; if (x == k) goto next; if (x < 0) break; if (x > 90) return s * 1000 + i * 10 + j; x + t; }); t ^= s; if (j == 2) s -= seen(j + s); }
    s += row[i & 7]; taking(s, t); next: t += i; }
  return s + t; }
/* the same with nothing but that statement in the loop */
long taken(int n) { long s = 1, t = 2, u = 3, v = 4; for (int i = 0; i < n; i++) { t += s ^ u; taking(s, t); u = u * 3 + v; v ^= s + i; } return s + 3 * t + 5 * u + 7 * v; }
/* two words a call takes and gives, an object's address in the loop */
long twos(int n) { struct two p = { 1, 2 }; long z = 0; for (int i = 0; i < n; i++) { p = pair(i, p); z = z * 5 + p.a - p.b; row[i & 7] += i; } return z + p.a; }
int *far_row(int n) { int *p = 0, *q = row; for (int i = 0; i < n; i++) { p = i & 1 ? row : q + 1; q = row + 2; } return p; }
/* a jump into a loop; a switch and a continue in one */
int into(int n, int k) { int s = 0; if (k) goto in; while (n-- > 0) { s = s * 2 + n; in: s ^= k + seen(s); k += 3; } return s; }
int letters(const char *p) { int s = 0, d = 1; for (; *p; p++) { switch (*p) { case 'a': s += d; break; case 'b': d *= 2; continue; case 'c': if (s > 9) goto done; s += 3; default: s++; } d += s; } done: return s * 100 + d; }
/* a variable's old value beside its new one */
int before(int n) { int a = n, s = 0; do s = s * 3 + a--; while (a > 0); return s; }
int apart(int n, int x) { int s = 0; while (n-- > 0) { int less = x < n; x += 3; if (less) s += x; else s ^= n; } return s; }
long tally; void count(int n) { for (int i = 0; i < n; i++) { tally += i * n; if (tally & 1) tally ^= i; } }
int olds(int n) { int a = 1, b = 0; for (int i = 0; i < n; i++) { int t = a; a += b; b = t; b += a++ * 2 - a; } return a * 31 + b; }
/* comparisons of each kind, narrow ones */
int less(const unsigned char *p, int n, unsigned m, long l) { int c = 0; for (int i = 0; i < n; i++) { if (p[i] < m) c++; if ((signed char) p[i] < 0) c += 10; if (p[i] - l >= 0) c += 100; c += (p[i] == 200) * 1000; } return c; }
/* a pointer of the loop's, its members as far off as the cells the emitter keeps of a frame (krev-1226) */
struct node { long v; struct node *next; long pad[15]; long a, b, c, d, e, f, g, h; long rest[35]; };
long far(const struct node *p) { long s = 0; for (; p; p = p->next) s = s * 3 + p->v + p->a - p->b + p->c * 5 + p->d + p->e * 7 - p->f + p->g * 2 + p->h; return s; }
long far_all(const struct node *p, int n) { long s = 0; for (int i = 0; i < n; i++) s = (s * 3 + p->rest[i]) % 1000003; return s; }
void far_set(struct node *p, int n) { for (; n--; p = p->next) { long own[4] = { n, 1, 2, 3 }; p->a = own[n & 3]; p->b = -n; p->c = own[0] * 7; p->d ^= n; p->e += own[1]; } }
