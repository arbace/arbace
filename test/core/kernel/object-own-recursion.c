/* K3 (doc/core/SPEC.md §15.42): a function that calls itself with a constant argument, in a unit with gcc's builtins on: no builtin's name, a
   recursion. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-own-recursion.main.c. Arbace's
   own, EPL-1.0. */
/* c2r-flags: -fhosted */
/* c2r-mutant: own-recursion */
static int depth(const int *tree, int at, int from) { return tree[at] ? 1 + depth(tree, tree[at], 0) + from : from; }
int depth_of(const int *tree) { return depth(tree, 0, 5); }
unsigned long power(unsigned long x, unsigned n) { return n == 0 ? 1 : n == 1 ? x : n == 2 ? x * x : (n & 1 ? x : 1) * power(power(x, 2), n / 2); }
void hanoi(int n, const char *from, const char *to, void (*move)(const char *, const char *))
{
	if (n > 1) hanoi(n - 1, from, "spare", move);
	move(from, to);
	if (n > 1) hanoi(n - 1, "spare", to, move);
}
