/* keep: pragma weak */
#pragma weak hook
extern int hook(int);
int f(int x) { return hook ? hook(x) : 0; }
