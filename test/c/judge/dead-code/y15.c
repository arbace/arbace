extern int und(int); extern void abort(void); extern void exit(int); extern _Noreturn void nr(void); static int live(int x) { return x; }
enum { Z = 0, O = 1 }; static const int sc = 0; int gv; extern int eg; extern int wk __attribute__((weak)); int side(void);
volatile int vn;
struct S { int a, b; } gs; int f(int n) { if (!&gs.b) und(1); return n; }
int main(int argc, char **argv) { (void)argv; return argc > 99 ? f(argc) : 0; }
