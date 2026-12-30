#include <stdio.h>
struct quad { __int128 v; }; union both { __int128 v; long w[2]; };
struct whole { long a, b; } __attribute__((aligned(16))); struct empty16 { __int128 z[0]; long a, b; }; struct tight { __int128 v; } __attribute__((packed));
long r_int128(int, __int128), r_quad(int, struct quad), r_both(int, union both), r_whole(int, struct whole), r_empty16(int, struct empty16), r_tight(int, struct tight), r_calls(int);
struct quad r_quad_ret(int, struct quad); struct whole r_whole_ret(long);
long r_whole_stack(long, long, long, long, long, long, long, long, int, struct whole), r_quad_stack(long, long, long, long, long, long, long, long, int, struct quad);
long c_quad(int k, struct quad q) { printf("c_quad %d %ld %ld\n", k, (long)(q.v >> 64), (long)q.v); return 1; }
long c_whole(int k, struct whole q) { printf("c_whole %d %ld %ld\n", k, q.a, q.b); return 1; }
long c_empty16(int k, struct empty16 q) { printf("c_empty16 %d %ld %ld\n", k, q.a, q.b); return 1; }
long c_tight(int k, struct tight q) { printf("c_tight %d %ld %ld\n", k, (long)(q.v >> 64), (long)q.v); return 1; }
int main(void) {
  __int128 v = ((__int128)1 << 64) + 2; struct whole w = { 3, 4 }; struct empty16 e = { .a = 6, .b = 7 }; struct tight t = { v }; struct quad q = r_quad_ret(8, (struct quad){ v });
  printf("int128 %ld\nquad %ld\nboth %ld\nquad_ret %ld %ld\n", r_int128(9, v), r_quad(9, (struct quad){ v }), r_both(9, (union both){ v }), (long)(q.v >> 64), (long)q.v);
  printf("whole %ld\n", r_whole(9, w)); printf("empty16 %ld\n", r_empty16(9, e)); printf("tight %ld\n", r_tight(9, t));
  w = r_whole_ret(40); printf("whole_ret %ld %ld\n", w.a, w.b);
  printf("whole_stack %ld\n", r_whole_stack(0, 0, 0, 0, 0, 0, 0, 0, 9, w)); printf("quad_stack %ld\n", r_quad_stack(0, 0, 0, 0, 0, 0, 0, 0, 9, q));
  printf("calls %ld\n", r_calls(9)); return 0; }
