/* object-shown-toast.c's harness (core-kernel c2r-objects-judge): gcc and c2r refuse the fixture, so it says who calls and never runs. Arbace's own, EPL-1.0. */
extern int feast(int (*)(int, ...)), supper(int);
int pour(int n) { return n; }
static int nobody(int n, ...) { return n; }
int main(void) { return feast(nobody) + supper(2); }
