/* keep: constructor */
/* keep: side++ */
extern int side;
static void on_start(void) __attribute__((constructor));
static void on_start(void) { side++; }
int f(void) { return side; }
