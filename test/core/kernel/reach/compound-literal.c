/* keep: { 1, 2 } */
static int *cells = (int[]){ 1, 2 };
static int *never = (int[]){ 3, 4 };
int f(void) { return cells[1]; }
