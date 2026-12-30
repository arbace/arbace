/* Our own writing (knative-1226): code that finds every address from where it stands.
 * nobj-opts: -fPIC
 * nobj-regs: body
 * nobj-no-reloc: R_X86_64_32S
 * nobj-section-amd64: .data.rel.ro WA
 * nobj-mutant: pic-absolute
 * nobj-mutant: table-ro
 */
typedef int (*step_t)(int);
static int count, row[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
int shared[4] = { 10, 20, 30, 40 }; long total;
extern int theirs[3]; int their_step(int);
static int up(int x) { return x + 1; }
int down(int x) { return x - 1; }
static const step_t steps[] = { up, down, their_step };
static struct { const char *name; int *at; } named[2] = { { "row", row + 2 }, { "shared", shared + 1 } };
step_t pick(int i) { return i == 0 ? up : i == 1 ? down : their_step; }
const char *text(int i) { switch (i) { case 0: return "none"; case 1: return "one"; case 2: return "two"; case 3: return "three"; case 4: return "four"; } return named[i & 1].name; }
long sum(int n) { long s = 0; int *p = row, *e = &row[n]; for (; p < e; p++) s += *p + shared[p - row & 3] + theirs[1]; total += s; count++; return s + count; }
int *place(int i) { return i < 0 ? &theirs[2] : i > 8 ? named[1].at : &row[i]; }
int apply(int i, int x) { return steps[i](x) + pick(i)(x) * 100; }
