extern int und(int); extern void abort(void); extern void exit(int); extern _Noreturn void nr(void); static int live(int x) { return x; }
enum { Z = 0, O = 1 }; static const int sc = 0; int gv;
int f(int n) { static void *t[] = { &&b }; if (n == 3) goto *t[0]; goto *&&a; b: und(1); a: return n; }
int main(int argc, char **argv) { (void)argv; return argc > 99 ? f(argc) : 0; }
