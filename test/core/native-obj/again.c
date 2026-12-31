/* Our own writing: objects declared again after the declaration that gives them their value.
 * nobj-mutant: last-declared
 */
int early = 4; int early;
int amid; int amid = 5; int amid; extern int amid;
static int held = 7; static int held; int next(void) { return held++; }
int row[] = { 1, 2, 3 }; int row[3]; int room[4]; int room[];
struct s { int x, y; } pair = { 8, 9 }; struct s pair; const int fixed = 10; const int fixed;
int wide __attribute__((aligned(64))) = 11; int wide;
int main_sum(void) { return early * 1000 + amid * 100 + row[2] * 10 + pair.y + fixed + wide + (int) (sizeof room); }
