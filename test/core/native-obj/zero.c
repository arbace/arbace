/* Our own writing (knative-1226): what C leaves without a value begins as zero, each time its declaration is reached. (Only an
 * object whose bytes are looked at: gcc 15.2 -O1 still takes any value for one read directly.)
 * nobj-opts: -ftrivial-auto-var-init=zero
 * nobj-opts-arm64: -ftrivial-auto-var-init=zero
 * nobj-mutant: no-zero
 * nobj-mutant: keep-rooms
 * nobj-bytes: room 230
 * nobj-bytes-arm64: room 110
 */
struct pad { char c; long l; short s; };
void look(const void *p, unsigned long n);
void scribble(void);
long scalars(int turn) { long sum = 0; for (int i = 0; i < 3; i++) { int n; unsigned char b; long *p; look(&n, sizeof n); look(&b, 1); look(&p, sizeof p); sum = sum * 10 + n + b; n = turn + i; b = 7; p = &sum; look(&n, sizeof n); } return sum; }
void room(void) { long a[9]; struct pad q; union { char c; long l[3]; } u; look(a, sizeof a); look(&q, sizeof q); look(&u, sizeof u); }
void padded(char c, long l) { struct pad q = { c, l, 3 }; look(&q, sizeof q); struct pad r = { .s = 5 }; look(&r, sizeof r); look(&(struct pad){ c, 1, 2 }, sizeof r); }
