/* limits-five-1224 (doc/core/SPEC.md §12.11): a volatile member of a packed struct, under its type's alignment. Rust promises no
   single access for one read through c2r_rt::Unaligned; that gcc and the pinned rustc make one is read from their assembly. */
/* c2r-text: as *const c2r_rt::Unaligned<i32> */
/* c2r-one-access: get_int movl */
/* c2r-one-access: put_int movl */
/* c2r-one-access: get_long movq */
/* c2r-one-access: put_long movq */
/* c2r-one-access: get_short movw|movswl|movzwl */
/* the control: four accesses, by the program's own text */
/* c2r-many-access: get_bytes */
struct __attribute__((packed)) P { char c; volatile int i; volatile long l; volatile short s; };
int get_int(struct P *p) { return p->i; }
void put_int(struct P *p, int v) { p->i = v; }
long get_long(struct P *p) { return p->l; }
void put_long(struct P *p, long v) { p->l = v; }
short get_short(struct P *p) { return p->s; }
int get_bytes(volatile unsigned char *p) { int a = p[1], b = p[2], c = p[3], d = p[4]; return a | b << 8 | c << 16 | d << 24; }
