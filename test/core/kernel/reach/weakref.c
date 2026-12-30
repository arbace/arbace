/* keep: weakref */
/* keep: there */
extern int there(int);
static int here(int) __attribute__((weakref("there")));
int f(int x) { return here ? here(x) : 0; }
