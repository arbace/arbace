/* Our own writing (knative-1226): functions that sign the way back, and the address asked for without its signature.
 * nobj-opts-arm64: -mbranch-protection=pac-ret
 * nobj-says: paciasp
 * nobj-says: autiasp
 * nobj-says: xpaclri
 */
extern int leaf(int);
int walk(int n) { return n ? walk(n - 1) + leaf(n) : 0; }
const char *way(void) { return __builtin_return_address(0); }
struct big { long a[40]; }; extern void fill(struct big *);
long far_frame(int k) { struct big b[4]; long s = 0; for (int i = 0; i < 4; i++) { fill(&b[i]); s += b[i].a[k] * (i + 1); } return s; }
