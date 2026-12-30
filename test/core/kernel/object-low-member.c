/* A member that gcc places under its type's alignment while the structure's own alignment is higher (doc/core/SPEC.md §15.84): `packed` beside `aligned`, one packed
   member among others. Rust has no repr(packed) with align(N): the structure is repr(C, align(N)), such a member a c2r_rt::Low<T>. Read, written, copied, initialized,
   its address taken, volatile, inside another structure. Arbace's own, EPL-1.0. */
/* c2r-text: c2r_rt::Low< */
/* c2r-mutant: low-member */
/* c2r-mutant-refused: the checker's 1 */
/* c2r-opt: 2 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct both { u8 m; u16 n; u32 o; } __attribute__((__packed__, __aligned__(8)));
struct apart { u8 m; u16 n; u32 o; } __attribute__((__packed__)) __attribute__((__aligned__(4)));
struct bits { u8 m; u32 f : 5, g : 20; u16 n; } __attribute__((__packed__, __aligned__(8)));
struct rows { u8 m; u16 n[4]; u64 p; } __attribute__((__packed__, __aligned__(8)));
struct one { char c; int x __attribute__((__packed__)); long y; };
struct point { int a, b; };
struct deep { u8 m; struct point at; union { u32 w; u8 b[4]; } u; struct { u16 k; u32 l; }; u8 *q; } __attribute__((__packed__, __aligned__(16)));
struct holder { u16 before; struct both in; struct one two[2]; u8 after; };
struct tight { u8 before; struct both in; } __attribute__((__packed__));
extern u8 shared[];
struct both plain_static = { 1, 0x203, 0x4050607 };
struct rows row_static[2] = { { 1, { 2, 3 }, 4 }, [1] = { .p = ~0ul } };
struct deep deep_static = { 9, { -1, -2 }, { .w = 0x11223344 }, { 5, 6 }, shared + 2 };
struct one zeroed;
u64 sizes(int i) {
  u64 v[] = { sizeof(struct both), _Alignof(struct both), __builtin_offsetof(struct both, o), sizeof(struct apart), _Alignof(struct apart), sizeof(struct bits), sizeof(struct rows),
              __builtin_offsetof(struct rows, p), sizeof(struct one), __builtin_offsetof(struct one, x), sizeof(struct deep), __builtin_offsetof(struct deep, l), sizeof(struct holder),
              __builtin_offsetof(struct holder, two[1].x), sizeof(struct tight), _Alignof(struct tight) };
  return v[i];
}
u64 read_both(struct both *p, struct apart *q) { return p->n + p->o * 3ul + q->n * 5ul + q->o; }
void write_both(struct both *p, u32 v) { p->n = v; p->o += v; p->o ^= 0x80; p->n++; --p->n; p->m = v >> 3; }
u64 read_bits(struct bits *p) { return p->f + p->g * 100ul + p->n * 7ul; }
void write_bits(struct bits *p, u32 v) { p->g = v; p->n = v; p->f++; }
u64 read_rows(struct rows *p, int i) { return p->n[i] + p->p; }
void write_rows(struct rows *p, int i, u16 v) { p->n[i] = v; p->n[3] -= p->n[i]; p->p <<= 1; }
u16 *into(struct rows *p, int i) { return &p->n[i]; }
u32 *address(struct both *p) { return &p->o; }
long read_one(struct one *p) { return p->x + p->y; }
long read_deep(struct deep *p, int i) { return p->at.a + p->at.b * 2l + p->u.b[i] + p->k + p->l + p->q[i]; }
void write_deep(struct deep *p, int v) { p->at = (struct point){ v, v + 1 }; p->at.b *= 3; p->u.b[2] = v; p->l = v; p->k |= 0x100; p->q++; }
struct both made(u32 v) { struct both b = { .o = v, .n = v >> 8 }; b.m = b.n; return b; }
u64 taken(struct both b) { b.n += 2; return b.n + b.o; }
u64 copied(struct holder *h, struct both *b) { struct both c = h->in; h->in = *b; *b = c; h->two[1] = h->two[0]; h->two[1].x -= 1; return c.o + h->in.n + h->two[1].x; }
u64 in_tight(struct tight *t) { t->in.o++; return t->in.n + t->in.o; }
u32 quick(volatile struct both *p) { u32 v = p->o; p->n = 7; p->o = v + 1; return v + p->n; }
u64 local(int k) { struct rows r = { .n = { [2] = k } }, s[2] = { r }; s[1].p = k; s[1].n[1] = 3; return s[0].n[2] + s[1].p * 10 + s[1].n[1] + (((u64)&r | (u64)&s[1]) & 7); }
