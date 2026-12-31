/* Our own writing: what is known of a trailing array's size, by the last word the options have on it.
 * nobj-opts: -O2 -fstrict-flex-arrays=3 -fno-strict-flex-arrays
 * nobj-opts-arm64: -O2 -fstrict-flex-arrays=3 -fno-strict-flex-arrays
 * nobj-with: --hosted
 * nobj-mutant: strict-first
 * nobj-mutant-arm64: strict-first
 */
struct four { int n; char t[4]; }; struct none { int n; char t[0]; }; struct open { int n; char t[]; }; struct mid { char t[4]; int n; };
#define SIZE(n, s) unsigned long n(struct s *p) { return __builtin_object_size(p->t, 1); }
SIZE(four, four) SIZE(none, none) SIZE(opened, open) SIZE(mid, mid)
