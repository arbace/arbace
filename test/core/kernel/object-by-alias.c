/* An internal function with an external alias, which another unit's C calls (doc/core/SPEC.md §15.60): its values are asked for as an external function's are.
   A vector and a packed structure, which gcc and rustc pass in different places, were read from registers nobody wrote, with nothing said. Judged against
   gcc's object of this file, its harness calling each by its alias (object-by-alias.main.c). Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: the function own_vector, a vector by value */
/* c2r-refused: the function own_weak, a vector by value */
/* c2r-refused: the function own_packed, a struct by value */
/* c2r-printed: plain other */
/* c2r-mutant: alias-callee */
typedef int four __attribute__((__vector_size__(16)));
struct bits { unsigned int low : 5, high : 7; };
struct __attribute__((__packed__)) entry { unsigned char tag; struct bits in; };
static __attribute__((__noinline__)) int own_vector(four v, int n) { return v[2] * n + v[0]; }
int out_vector(four, int) __attribute__((__alias__("own_vector")));
static __attribute__((__noinline__)) int own_weak(four v, int n) { return v[3] - n * v[1]; }
int out_weak(four, int) __attribute__((__weak__, __alias__("own_weak")));
static __attribute__((__noinline__)) int own_packed(struct entry e, int n) { return e.tag * n + e.in.high; }
extern __typeof__(own_packed) out_packed __attribute__((__alias__("own_packed")));
/* passed alike: printed, its alias with it */
static __attribute__((__noinline__)) int plain(long a, int n) { return (int)a - n; }
int out_plain(long, int) __attribute__((__alias__("plain")));
int other(int n) { return plain(n, 1) * 2; }
