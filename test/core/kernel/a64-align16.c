/* 16 bytes aligned to 16, passed by value alike by gcc 15.2.0 and rustc 1.99.1 (2026-12-26: this C and its harness by the one, c2r's text by the other at
   opt-level 1 and 2, linked and run on arm64; doc/core/SPEC.md §15.69): from an even register on for an __int128, a record or union that holds one, an empty
   array of it; from any for a record aligned by its own `aligned` alone, and for one that `packed` lowers. One a member's `aligned` aligns is not alike, and
   refused (a64-refused.c). Each value comes after one int, so an even register shows. Arbace's own. */
/* c2r-text: extern "C" fn r_whole( */
/* c2r-text: extern "C" fn r_tight( */
/* c2r-text: extern "C" fn r_empty16( */
struct quad { __int128 v; }; union both { __int128 v; long w[2]; };
struct whole { long a, b; } __attribute__((aligned(16))); struct empty16 { __int128 z[0]; long a, b; }; struct tight { __int128 v; } __attribute__((packed));
long r_int128(int k, __int128 v) { return k * 1000 + (long)(v >> 64) * 10 + (long)v; }
long r_quad(int k, struct quad q) { return k * 1000 + (long)(q.v >> 64) * 10 + (long)q.v; }
long r_both(int k, union both u) { return k * 1000 + u.w[1] * 10 + u.w[0]; }
struct quad r_quad_ret(int k, struct quad q) { q.v += k; return q; }
long r_whole(int k, struct whole q) { return k * 1000 + q.b * 10 + q.a; }
long r_empty16(int k, struct empty16 q) { return k * 1000 + q.b * 10 + q.a; }
long r_tight(int k, struct tight q) { return k * 1000 + (long)(q.v >> 64) * 10 + (long)q.v; }
struct whole r_whole_ret(long a) { struct whole w; w.a = a; w.b = a + 1; return w; }
/* on the stack: at a multiple of 16 */
long r_whole_stack(long a, long b, long c, long d, long e, long f, long g, long h, int i, struct whole q) { return i * 1000 + q.b * 10 + q.a; }
long r_quad_stack(long a, long b, long c, long d, long e, long f, long g, long h, int i, struct quad q) { return i * 1000 + (long)(q.v >> 64) * 10 + (long)q.v; }
extern long c_quad(int, struct quad), c_whole(int, struct whole), c_empty16(int, struct empty16), c_tight(int, struct tight);
long r_calls(int k) {
  struct quad q; struct whole w; struct empty16 e; struct tight t;
  q.v = ((__int128)3 << 64) + 4; w.a = 5; w.b = 6; e.a = 8; e.b = 9; t.v = ((__int128)1 << 64) + 2;
  return c_quad(k, q) + c_whole(k, w) + c_empty16(k, e) + c_tight(k, t);
}
