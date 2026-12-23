static int f(const int *p, long a) { int s = *p; *(int *)a = 9; return s * 10 + *p; }
struct s { int v; int w; };
static long ad(void) { static int g; return (long)&g; }
static int one(void) { int x = 1; long a; __asm__("lea %1, %0" : "=r"(a) : "m"(x)); return f(&x, a); }
static int two(void) { struct s x = {1}; long a; __asm__("mov %1, %0" : "=r"(a) : "r"(&x.v)); return f(&x.v, a); }
static int three(void) { int x[2] = {1}; long a; __asm__("lea %[o], %0" : "=r"(a) : [o] "m"(x[0])); return f(x, a); }
static int four(const int *p) { int s = *p; __asm__ goto("jmp %l0" :::: out); return 0; out: return s * 10 + *p; }
static int five(int *p, int n) { __asm__("addl $4, (%0)" :: "r"(p) : "memory"); return n; }
static int six(int *p) { __asm__("movl $9, %0" : "=m"(*(p + 1))); return p[1]; }
static int seven(struct s *q) { __asm__("movl $9, %0" : "=m"(q->w)); return q->w; }
static int eight(const int *p, int i) { __asm__("negl %[n]" : [n] "+r"(i)); return p[i]; }
int main(void) { int y[2] = {1,2}; struct s v = {1,2}; return one() != 19 || two() != 19 || three() != 19 || four(y) != 11 || five(y, 3) != 3 || y[0] != 5 || six(y) != 9 || seven(&v) != 9 || eight(y + 1, 1) != 5; }
