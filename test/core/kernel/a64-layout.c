/* The layouts gcc gives aarch64 and not x86-64, printed by c2r with --target=aarch64-linux-gnu (kernel-arm64-c2r-1226, doc/core/SPEC.md §15.69).
   Judged: this C and its harness by the pinned gcc 15.2.0 on an arm64 host (a64-layout.out, its output). The Rust is judged as a text alone, by the
   lines below: no rustc for aarch64 has compiled it yet. */
/* c2r-text: [40402, 80803, 80404, 80801, 80404, 320816, 160414, 80404] */
/* c2r-text: [240808, 240816] */
/* c2r-text: repr(C, align(4)) */
/* c2r-machine: :unnamed-bits */
/* c2r-machine: :char-unsigned */
/* c2r-machine: :bitint-limb */
/* c2r-machine: :fn-align */
typedef unsigned char u8;
typedef unsigned long u64;

/* an unnamed bit-field aligns its record as a named one of its type */
struct skip { u8 kind; int : 5; u8 flags; };
struct wide_skip { u8 kind; long : 9; u8 flags; };
/* of width 0: the next member at its type's boundary, and the record aligned by it */
struct cut { u8 kind; int : 0; u8 flags; };
struct tail { u8 kind; u8 rest[2]; long : 0; };
struct packed_cut { u8 kind; int : 0; u8 flags; } __attribute__((packed));
struct outer { u8 lead; struct skip in; u8 mid; struct tail t; u8 last; };
struct run { u8 n; struct skip rows[3]; };
/* a named one beside, whose bits must stand where gcc's are */
struct mix { u8 kind; unsigned int : 4; unsigned int hi : 7; int : 0; u8 end; };

/* a union's, which only asks for room, where the named members have the size and the alignment without it */
struct room { u8 kind; union { u8 *at; u64 : 64; } __attribute__((aligned(8))); union { unsigned int v; short : 9; } n; };

struct skip g_skip = { 1, 2 };
struct cut g_cut = { 3, 4 };
struct outer g_outer = { 5, { 6, 7 }, 8, { 9, { 10, 11 } }, 12 };
struct run g_run = { 2, { { 1, 2 }, { 3, 4 }, { 5, 6 } } };

#define PLACE(t, m) (sizeof(t) * 10000 + _Alignof(t) * 100 + __builtin_offsetof(t, m))
/* sizes, alignments and offsets as constants: the numbers the checker computed, in the text as such */
const u64 places[] = {
  PLACE(struct skip, flags), PLACE(struct wide_skip, flags), PLACE(struct cut, flags), PLACE(struct tail, rest),
  PLACE(struct packed_cut, flags), PLACE(struct outer, t), PLACE(struct run, rows[2].flags),
  PLACE(struct mix, end),
};
const u64 room_places[] = { PLACE(struct room, at), PLACE(struct room, n) };
const unsigned int n_places = sizeof places / sizeof places[0];

int char_sign(void) { char c = (char)0xf0; return c < 0 ? -1 : c; }
long char_wide(const char *p) { return p[0] * 256L + p[1]; }
unsigned long wide_int(void) { return sizeof(_BitInt(100)) * 100 + _Alignof(_BitInt(65)); }
unsigned long fn_align(void) { return __alignof__(char_sign); }

u8 skip_get(const struct skip *p) { return p->kind * 16 + p->flags; }
void skip_set(struct skip *p, u8 v) { p->flags = v; }
int run_sum(const struct run *r) { int s = 0; for (int i = 0; i < r->n; i++) s += r->rows[i].flags; return s; }
void mix_set(struct mix *m, unsigned int v) { m->hi = v; m->end = 0xee; }
unsigned int mix_get(const struct mix *m) { return m->hi; }
int room_pass(const struct room *p) { struct room r = *p; r.n.v++; return r.kind + *r.at * 10 + (int)r.n.v * 1000; }
u8 *outer_last(struct outer *o) { return &o->last; }
struct cut *next_cut(struct cut *p) { return p + 1; }
