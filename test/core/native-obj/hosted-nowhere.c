/* Our own writing: names that may stand nowhere, asked from code that runs wherever it is put: some the other file has, some nobody has.
 * nobj-with: --hosted
 * nobj-opts: -fPIE
 * nobj-opts-arm64: -fPIE
 * nobj-regs: body
 * nobj-mutant: nowhere-near
 */
#define WEAK extern __attribute__((weak))
WEAK int there, gone; WEAK void ring(int), silent(int); WEAK __attribute__((visibility("hidden"))) char shut[]; WEAK long row[4];
int *which(int k) { return k ? &there : &gone; }
int count(void) { int n = 0; if (&there) n += there; if (&gone) n += 1000 + gone; if (row) n += row[2]; if (shut) n += 2000; return n; }
void call(int k) { if (ring) ring(k); if (silent) silent(k); }
void (*bell(int k))(int) { return k ? ring : silent; }
char *behind(void) { return shut + 3; }
long *third(int k) { return row + k; }
