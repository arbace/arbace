extern int und(int); extern void abort(void); extern void exit(int); extern _Noreturn void nr(void); static int live(int x) { return x; }
enum { Z = 0, O = 1 }; static const int sc = 0; int gv;
int f(int n) { if (0) { lab: und(1); } if (n) goto lab; return n; }
int main(int argc, char **argv) { (void)argv; return argc > 99 ? f(argc) : 0; }
