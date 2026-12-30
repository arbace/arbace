/* Our own writing: a unit for a small program, whose code and objects stand near one another (-mcmodel=tiny): the addresses this back end makes reach further and serve it as well.
 * nobj-opts-arm64: -mcmodel=tiny
 * nobj-regs: body
 */
#ifndef __AARCH64_CMODEL_TINY__
#error "the model has no name"
#endif
extern int kettle[5]; extern long lid(long);
static int shelf[6] = { 2, 3, 5, 7, 11, 13 }; static long poured; const char label[] = "tea"; int cups = 3;
static long stir(long a) { poured += a; return a - 1; }
static long (*const hands[])(long) = { stir, lid };
int *spot(int i) { return i & 1 ? &kettle[i] : &shelf[i]; }
long serve(int i, long a) { cups++; return hands[i & 1](a) * 10 + cups + label[i]; }
const char *said(int i) { switch (i) { case 0: return "hot"; case 1: return "warm"; case 2: return "cold"; case 3: return "iced"; case 4: return "gone"; } return label; }
long all(void) { return poured; }
