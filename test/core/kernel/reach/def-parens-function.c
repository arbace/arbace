/* keep: return x + 1 */
typedef int num;
static num plus(num);
static num (plus(num x)) { return x + 1; }
int f(int x) { return plus(x); }
