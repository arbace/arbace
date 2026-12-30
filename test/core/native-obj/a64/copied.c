/* Our own writing (knative-1226; the fault kread2-1226's): a structure of 2 to 16 bytes copied in whole pieces, 8, 4, 2 and 1 bytes from its beginning on, not byte by byte: what
 * another processor reads or writes meanwhile is a word of it, as with gcc's code. No routine is called for one.
 * nobj-regs: body
 * nobj-absent: rt.memmove
 * nobj-mutant: copy-bytes
 */
#define S(n) struct s##n { unsigned char b[n]; }; void put##n(struct s##n *d, const struct s##n *s) { *d = *s; } \
	void swap##n(struct s##n *d, struct s##n *s) { struct s##n t = *d; *d = *s; *s = t; } int first##n(const volatile struct s##n *s, int i) { struct s##n t = *(const volatile struct s##n *)s; return t.b[i]; }
S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) S(13) S(14) S(15) S(16)
union tide { struct { unsigned short high, low; }; unsigned both; }; int falls(union tide *now) { union tide t = *(volatile union tide *)now; return t.high - t.low; } void rises(union tide *now, union tide t) { *(volatile union tide *)now = t; }
