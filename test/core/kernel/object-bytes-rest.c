/* The closest part behind a union's member that is as large as the union, `v->text` of a parameter v: gcc 15.2 says nothing of it in the function itself and, where it inlines the function, all the bytes of the object there, the union's or
   what goes on behind it (doc/core/SPEC.md §15.56). A static function that every call names takes them; before, the copy's check was left out without a word. Of a smaller member, `v->little`, gcc says one or the other, and the row `lost` says so.
   And an allocation that a macro's statement expression of more than one statement gives, one of two in its last, kept in a local: the block's, 56 bytes of a chest. Judged with object-bytes-rest.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-lost: little_of */
/* c2r-mutant: os-rest */
/* c2r-mutant: os-laid */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
#define PART(p) (long)__builtin_object_size(p, 1)
#define DYN(p) (long)__builtin_dynamic_object_size(p, 1)
void *fetch(size n) __attribute__((__alloc_size__(1)));
void use(void *), give(void *), note(int, long, long), too_long(size, size), put(void *, const void *, size);
size next(void);
int short_of;
union value { unsigned char b; unsigned long all[4]; char text[32]; char little[8]; };
struct holds { int k; union value u; int last; };
ALWAYS int copy(char *to, const char *from, size n) { size room = DYN(to); if (room < n) { too_long(room, n); return -1; } put(to, from, n); return 0; }
static int take(union value *v, int kind, const char *from) {
  switch (kind) { case 1: v->b = 7; break; case 2: { size n = next(); if (n > 90) return -2; return copy(v->text, from, n); } default: v->all[1] = 5; }
  return 0;
}
static inline void parts(int k, union value *v) { note(k, PART(v->text), DYN(v->text)); }
static inline void little_of(union value *v, size n) { if ((size)DYN(v->little) < n) short_of++; }
int set(int kind, const char *from, int (*seen)(union value)) { union value v; int e; use(&v); e = take(&v, kind, from); if (e) return e; return seen(v); }
void one(void) { union value v; use(&v); parts(1, &v); little_of(&v, 1); use(&v); }
void inside(void) { struct holds h; use(&h); parts(2, &h.u); use(&h); }
void block(void) { union value *v = fetch(64); parts(3, v); use(v); give(v); }
void row(void) { union value v[3]; use(v); parts(4, &v[1]); parts(5, v); use(v); }
void far(union value *v) { parts(6, v); }
/* A chest whose bytes are reckoned from its type; whether it is made by day or late, it is fetched, and `late` counts beside */
struct chest { struct { short keys, wards; } lock; char drawer[42]; struct { char maker[9]; } lid; };
int late;
#define MADE(T, many) ({ const size bytes_ = (many) * sizeof(T); if (next() >= 40) late++; late & 1 ? (T *)fetch(bytes_) : (T *)fetch(bytes_); })
ALWAYS size left_out(void *in, const char *what, size n) {
  const int room = __builtin_object_size(in, 0);
  if (room >= 0 && n > (size)room) { too_long(room, n); return n; }
  put(in, what, n);
  return 0;
}
struct chest *packed(const char *things, const char *maker, size n) {
  struct chest *c = MADE(struct chest, 1);
  if (!c) return c;
  if (left_out(c->drawer, things, n)) goto unpacked;
  if (maker) n = left_out(&c->lid, maker, sizeof c->lid); else n = 0;
  if (!n) return c;
unpacked:
  give(c);
  return 0;
}
/* (one such expression within another) */
size lock_alone(const char *key, size n) {
  struct chest *c = ({ const size bytes_ = sizeof *c; (struct chest *)({ void *wood_; if (late > 1) wood_ = fetch(bytes_); else { wood_ = fetch(bytes_); late += 5; } wood_; }); });
  n = left_out(&c->lock, key, n);
  give(c);
  return n;
}
