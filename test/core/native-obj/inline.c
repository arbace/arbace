/* Our own writing (knative-1226): an inline definition makes no symbol; a call may take it, its address is the other unit's.
 * nobj-mutant: inline-own
 */
inline int step(int k) { return k + 1; }
extern inline __attribute__((__gnu_inline__)) int stride(int k) { return k + 2; }
static inline int own(int k) { return k + 3; }
int (*const table[])(int) = { step, stride, own };
int (*step_at(int i))(int) { return i == 0 ? step : i == 1 ? stride : own; }
int walk(int k) { return own(stride(step(k))); }
