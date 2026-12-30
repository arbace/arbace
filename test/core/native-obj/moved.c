/* Our own writing (knative-1226): a structure of 17 to 200 bytes copied, onto itself too, and memmove's of a constant size over ranges that lie over each other either way.
 * nobj-regs: body
 */
typedef unsigned long ul;
#define S(n) struct s##n { unsigned char b[n]; }; void put##n(struct s##n *d, const struct s##n *s) { *d = *s; } void over##n(unsigned char *d, unsigned char *s) { __builtin_memmove(d, s, n); }
S(17) S(20) S(24) S(31) S(32) S(40) S(63) S(64) S(65) S(100) S(127) S(128) S(129) S(200)
