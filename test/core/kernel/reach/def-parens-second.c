/* keep: { 5, 6 } */
typedef int num;
static num pair[2];
static num other[2], (pair[2]) = { 5, 6 };
int f(void) { return pair[1]; }
