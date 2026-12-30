/* keep: B1 = 7 */
enum e1 { A1, B1 = 7 };
static int cells[B1];
int f(void) { return sizeof(cells); }
