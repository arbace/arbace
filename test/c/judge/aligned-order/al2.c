/* 879's review 3 (data/879/review/al2.c): gcc 15.2's offsets 32 32 8 32 8 16 16 16 16 16 (main, 2026-12-20); status 0 when equal */
struct s1 { char c; int x __attribute__((aligned(32), aligned(8))); };
struct s2 { char c; int x __attribute__((aligned(8), aligned(32))); };
typedef int T1 __attribute__((aligned(32), aligned(8)));
typedef int T2 __attribute__((aligned(8), aligned(32)));
struct s3 { char c; T1 x; };
struct s4 { char c; T2 x; };
struct s5 { char c; int *__attribute__((aligned(32), aligned(8))) p; };
struct s6 { char c; int *__attribute__((aligned(16))) p; };
struct s7 { char c; int (__attribute__((aligned(16))) x); };
struct s8 { char c; int __attribute__((aligned(16))) *p; };
struct s9 { char c; _Alignas(8) _Alignas(16) int x; };
struct s10 { char c; int x __attribute__((aligned(16))) __attribute__((aligned(4))); };
#define O(s,m) __builtin_offsetof(struct s, m)
int main(void) {
  int e[] = {32,32,8,32,8,16,16,16,16,16};
  int g[] = {O(s1,x),O(s2,x),O(s3,x),O(s4,x),O(s5,p),O(s6,p),O(s7,x),O(s8,p),O(s9,x),O(s10,x)};
  int r = 0;
  for (int i = 0; i < 10; i++) if (e[i] != g[i]) r |= 1 << i;
  return r & 0xff ? r & 0xff : r >> 2;
}
