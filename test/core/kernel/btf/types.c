/* kbtf-1226: how each type is said in BTF (doc/core/BTF.md). */
typedef unsigned int u32; typedef const int ci; typedef int arr3[3]; typedef const int carr[2];
typedef struct { int counter; } atomic_t;
struct list_head { struct list_head *next, *prev; };
struct fwd; union ufwd; enum efwd;
enum e { A, B = 5, C = -1 }; enum pos { P0, P1 = 0x80000000u }; enum big { G = 0x100000000ull, H = 1 }; enum bigs { K = -0x100000000ll };
enum __attribute__((packed)) tiny { T0, T1 };
struct bits { unsigned a:3, :2, b:7; int s:4; unsigned long l:40; _Bool f:1; enum e en:4; u32 u:32; int z; };
struct one { int c[4][3]; arr3 m[2]; carr k; char flex[]; };
struct anon { union { int i; struct { short p, q; }; }; struct { int z; } named; struct list_head h; };
struct q { const volatile u32 *p1; volatile const int *p2; ci *p3; const ci *p4; int *const p5; int *restrict p6; const arr3 *p7; const struct list_head *const p8; void *v; const void *cv; volatile arr3 va; };
struct fns { int (*f1)(int a, const char *restrict b, ...); void (*f2)(void); int (*f3)(); u32 (*(*f4)(int))[3]; int (*arr[2])(struct fwd *, union ufwd *); __builtin_va_list ap; };
struct types { char a; signed char b; unsigned char c; short d; unsigned short e; long f; long long g; unsigned long long h; __int128 i; unsigned __int128 j; _Bool k; float m; double n; long double o; };
int g1; static struct bits g2; extern struct one g3; const int g4 = 3; const volatile arr3 g5;
struct anon *f(struct q *a, struct fns b, struct types *c, enum pos d, enum big e, enum bigs h, enum tiny t, int arr[4], const int k, int fn(int), arr3 aa, struct fwd *w, ...) { return (void *)&g3; }
static __attribute__((noinline)) int st(struct bits *x) { return x->a + g2.b; }
int h(void) { return st(&g2) + sizeof(struct types) + g4; }
void __attribute__((noreturn)) nr(int x) { for (;;) ; }
