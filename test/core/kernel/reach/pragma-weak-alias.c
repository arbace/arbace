/* keep: pragma weak */
/* keep: return x + 1 */
int body(int x) { return x + 1; }
#pragma weak other = body
int f(void) { return 0; }
