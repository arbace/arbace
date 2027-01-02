/* Our own writing: fills by a builtin in a unit that is linked with no memset (-finline-stringops=memset): of a size known only when it runs, of a constant's many bytes, of none, whose value
 * is taken; and a structure cleared whole. What the unit asks of others is what its text names.
 * nobj-opts-arm64: -finline-stringops=memset -fno-builtin
 * nobj-opts: -finline-stringops=memset -fno-builtin
 * nobj-beside-arm64: gcc
 * nobj-regs: body
 * nobj-no-undef: memset
 * nobj-mutant: fill-called
 */
typedef unsigned long size_t; struct basin { long water[40]; }; extern int depth(const char *, size_t);
int pour(char *to, int c, size_t n) { __builtin_memset(to, c, n); return depth(to, n); }
char *top(char *to, unsigned char c, int n) { return (char *)__builtin_memset(to + 1, c + 300, n) + n; }
int fill(int c) { char at[200]; __builtin_memset(at, c, sizeof at); __builtin_memset(at + 3, c + 1, 100); return depth(at, sizeof at); }
long drain(struct basin *b) { *b = (struct basin){ { 0 } }; __builtin_memset(&b->water[2], 255, sizeof b->water - 16); return b->water[1] + b->water[39]; }
int step(char *p) { char *q = p; __builtin_memset(q++, 'q', q == p ? 70 : 90); return q - p; }
