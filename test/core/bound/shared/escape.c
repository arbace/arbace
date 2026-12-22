/* The ways a shared place's address leaves the accesses the check can follow (doc/core/SPEC.md §20.7.1): each function here is to
   be refused by name, and so is the static below (bin/core-kernel shared). x is declared as shared.core declares it. */
#define PLACE _Alignas(64)
PLACE _Atomic int x;
PLACE _Atomic int turn;

_Atomic int *held = &x;                       /* a static's initial value */
struct { int k; _Atomic int *p; } cell;

extern void shared_wait(_Atomic int *p, int old);

_Atomic int *esc_return(void) { return &x; }
void esc_store(void) { held = &x; }
void esc_member(void) { cell.p = &x; }
long esc_integer(void) { return (long) &x + 4; }
int esc_index(int i) { return __atomic_load_n(&x + i, __ATOMIC_SEQ_CST); }
int esc_select(int i) { int other = 0; _Atomic int *p = i ? &x : (_Atomic int *) &other; return __atomic_load_n(p, __ATOMIC_SEQ_CST); }
int esc_two(int i) { _Atomic int *p = &x; if (i) p = &turn; return __atomic_load_n(p, __ATOMIC_SEQ_CST); }
int esc_loop(int n) { _Atomic int *p = &turn, *q = &x; int s = 0; while (n--) { s += __atomic_load_n(p, __ATOMIC_SEQ_CST); p = q; } return s; }
void esc_old(int i) { shared_wait(&turn, i); shared_wait((_Atomic int *) &cell + i, (int) (long) &x); }
int esc_bytes(void) { return ((char *) &x)[1]; }
int esc_compare(_Atomic int *p) { return p == &x; }

/* not an escape: one place through one variable, and through a conditional whose arms are the same place */
int fine(int i) { _Atomic int *p = &x; return i ? __atomic_load_n(p, __ATOMIC_SEQ_CST) : __atomic_load_n(i > 2 ? p : &x, __ATOMIC_SEQ_CST); }

/* nor two slots of one number and two classes, nor a compound assignment that C's builder makes a compare and swap of the
   unsigned type */
int fine_float(double f) { _Atomic int *p = &x; double g = f * 2; return __atomic_load_n(p, __ATOMIC_SEQ_CST) + (int) g; }
int fine_mul(void) { return x *= 3; }

int main(void) { return 0; }
