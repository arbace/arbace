/* Our own writing (rv-a64-native-1230): an array whose length is known when its declaration is reached begins as zero each time it is, as any
 * other automatic object does; before, it began with what the stack held. A granary weighs its bins before a sack is brought.
 * nobj-opts: -ftrivial-auto-var-init=zero
 * nobj-opts-arm64: -ftrivial-auto-var-init=zero
 * nobj-regs: body
 * nobj-mutant: no-zero
 */
struct bin { int sacks; char grain; short moist; };
void weigh(const void *p, unsigned long n);
void fill(void *p, unsigned long n);
void row(int bins) { long w[bins]; weigh(w, sizeof w); fill(w, sizeof w); }
void barn(int rows, int bins) { struct bin b[rows][bins]; weigh(b, sizeof b); fill(b, sizeof b); }
long seasons(int years) { long sum = 0; for (int y = 1; y <= years; y++) { unsigned char jar[y * 5]; for (int i = 0; i < y * 5; i++) sum = sum * 3 + jar[i]; fill(jar, sizeof jar); if (y == 3) continue; short tag[y]; sum += tag[y - 1]; fill(tag, sizeof tag); } return sum; }
int again(int bins) { int turn = 0;
next:; int b[bins]; weigh(b, sizeof b); fill(b, sizeof b); if (++turn < 3) goto next; return turn; }
int empty(int bins) { int first[bins]; int none[bins] = {}; weigh(none, sizeof none); weigh(first, sizeof first); return first[0] + none[bins - 1]; }
