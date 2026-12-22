/* CR6's units over one name in several translation units (doc/core/SPEC.md §16.16; queue 809): built without musl, in the
   order a.c b.c c.c d.c into ../c-statics.nodes and d.c c.c b.c a.c into ../c-statics-rev.nodes (CI_NO_MUSL=1 bin/ci nodes),
   which bin/core-kernel units sample raises, splits and links back byte for byte. This file: an internal xdigits (its bytes
   d.c's), an external shared, an internal count, a static twice (c.c's has another body), a static inline bits (b.c's and
   d.c's the same), a block-scope static count beside the file-scope one. */
static const char xdigits[] = "0123456789abcdef";
int shared = 1;
static int count = 10;
static int twice(int v) { return v * 2; }
static inline int bits(int v) { return v & 0xff; }
int b_digit(int);
int c_val(void);
int d_val(void);
static int bump(void) { static int count = 100; return ++count; }
int main(void) {
  return xdigits[3] + bits(xdigits[2]) + twice(b_digit(5)) + c_val() + d_val() + shared + count + bump();
}
