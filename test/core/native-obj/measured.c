/* Our own writing (small-c2-1231): a local written, where a declarator's type evaluates it, in an array's size. What the function writes is asked
 * of these places too; without them the local keeps its first value, and an if on it is gone.
 * nobj-mutant: type-unsaid
 */

/* a joiner's planks: the length is noted while the plank is cut */
int plank(int n) { int k = 0; int v[(k = n) + 1]; v[0] = k; if (k) return v[0] + (int)sizeof v; return -1; }
int rack(int n) { int k = 0; int v[2][(k = n) + 1]; v[1][0] = 4; if (k) return v[1][0] + (int)sizeof v; return -1; }
int sheet(int n) { int k = 0; typeof(int[k = n + 1]) *p; if (k) return k + (int)sizeof *p; return -1; }
int pattern(int n) { int k = 0; typedef int row[k = n + 1]; if (k) return k + (int)sizeof(row); return -1; }
int chips(int n) { int k = 0; int v[k++ + n + 1]; v[0] = 2; while (k) { k--; v[0]++; } return v[0]; }
int notch(int n) { int k = 0, r; int v[(k = n) + 1]; v[0] = 1; __asm__("movl %1, %0" : "=r"(r) : "ri"(k)); return r + v[0]; }
