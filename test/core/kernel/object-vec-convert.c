/* __builtin_convertvector: each lane converted as C converts a value of it, to a lane of the same size, a wider or a narrower one, a number with a
   fraction or not; its second operand is a type, no value (doc/core/SPEC.md §15.3). The vectors are read and written behind pointers.
   Judged against gcc's object of this file, linked with object-vec-convert.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: vec-convert */
#define V(t, n) __attribute__((__vector_size__((n) * sizeof(t)))) t
typedef V(int, 4) ints;
typedef V(float, 4) floats;
typedef V(double, 4) doubles;
typedef V(signed char, 4) bytes;
typedef V(unsigned long, 4) longs;
void to_floats(floats *to, const ints *from) { *to = __builtin_convertvector(*from, floats); }
void to_ints(ints *to, const doubles *from) { *to = __builtin_convertvector(*from * 2.0, ints); }
void to_longs(longs *to, const bytes *from) { *to = __builtin_convertvector(*from, longs); }
void to_bytes(bytes *to, const longs *from) { *to = __builtin_convertvector(*from, bytes); }
