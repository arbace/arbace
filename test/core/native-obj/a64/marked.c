/* Our own writing (lm-goto-1231): what a branch by a register may come to is marked where the options ask it: a function's beginning, signed or not, and each label a `goto *` may take; a label
 * that plain jumps alone name is not.
 * nobj-opts-arm64: -mbranch-protection=pac-ret+bti
 * nobj-says: bti\s*c
 * nobj-says: bti\s*j
 * nobj-says: paciasp
 * nobj-mutant-arm64: bti-none
 * nobj-mutant-arm64: bti-label
 */
extern int leaf(int);
int plain(int n) { return n * 3 + 1; }
int (*const ask)(int) = plain;
/* a lamp's switch: three lights by a table, off by a plain jump */
int lamp(const unsigned char *at, int bright)
{
	static const void *const light[4] = { &&red, &&green, &&white, &&white };
	for (;; at++) {
		if (*at == '.') goto off;
		goto *light[*at & 3];
red:		bright += leaf(bright); continue;
green:		bright -= 5; continue;
white:		bright *= 2;
	}
off:	return bright;
}
