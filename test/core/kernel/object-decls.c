/* K3-S7 (doc/core/SPEC.md §15.19): declarations an object build's unit holds, each a shape c2r refused or changed before: an
   array named before its definition completes it, an enumerator the reader takes for no symbol, a constant address through an
   integer, attributes after a pointer's `*`, a file-scope asm naming an internal object, a member of no size where a bit-field's
   run begins, gcc's isdigit folded, a structure only a member's function pointer names, an aligned member, a
   compound literal in a static's initializer, a va_list handed to the unit's own function
   and one a structure holds, a variadic function's address in a static, a pointer to an array of no size, a
   conditional constant in a static. Judged by core-kernel
   c2r-objects-judge against gcc's object of this file, linked with object-decls.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-text: #[used] */
/* c2r-text: link_section = "listing" */
/* c2r-no-undef: isdigit */
/* c2r-mutant: array-late */
/* c2r-mutant: static-iptr */
/* c2r-mutant: ptr-attrs */
/* c2r-mutant: fasm-sym */
/* c2r-mutant: bit-empty-member */
/* c2r-mutant: isdigit-call */
/* c2r-mutant: fnp-struct */
/* c2r-mutant: member-aligned */
/* c2r-mutant: static-literal */
/* c2r-mutant: va-proto */
/* c2r-mutant: va-decay */
/* c2r-mutant: va-member */
/* c2r-mutant: static-variadic */
/* c2r-mutant: ptr-unsized */
enum { false, true };

struct row { const char *name; int n; };
extern const struct row rows[];
extern const char digits[];

int rows_sum(int k) {
  int s = 0, i;
  for (i = 0; i < k; i++) s += rows[i].n + digits[i];
  return s;
}

const char digits[] = "0123456789";
const struct row rows[] = { { "one", 1 }, { "two", 20 }, { "three", 300 } };

int even(int v) {
  int r = false;
  if (v % 2 == 0) r = true;
  return r;
}

/* a listing of what stands in this file, which the harness walks: a section of its own, of places alone, and at each a line, the name of an object or of a
   function and its address, which came through an integer */
struct line { const char *name; void *at; };
static struct line rows_line = { "the rows", (void *)(unsigned long)&rows };
static const struct line even_line = { "even", (void *)(unsigned long)&even };
static struct line * __attribute__((__used__)) __attribute__((__section__("listing"))) first_line = &rows_line;
static const struct line * __attribute__((__used__)) __attribute__((__section__("listing"))) second_line = &even_line;
/* a whole object that is such an address, in no section */
static const char *by_number = (void *)(unsigned long)&digits;
int digit(int i) { return by_number[i]; }

/* a table's entry assembled at file scope, naming an internal object */
static int hidden = 41;
asm(".pushsection .data\n"
    ".globl hidden_at\n"
    ".balign 8\n"
    "hidden_at:\n"
    "\t.quad hidden\n"
    ".popsection\n");
int hidden_next(void) { return ++hidden; }

struct nolock {};
struct part { int a; struct nolock lock; unsigned on : 1; unsigned level : 3; int b; };

int part_sum(struct part *p) {
  p->on = 1;
  p->level = 5;
  return p->a + p->b + p->level * 100 + p->on * 1000 + (int)sizeof *p;
}

int count_digits(const char *s) {
  int n = 0;
  while (*s) n += __builtin_isdigit(*s++);
  return n;
}

/* a structure named by an operations table's function pointer alone; the second by one nothing here reads or calls */
struct handle { int fd; };
struct latch { long key; };
struct ops { int (*open)(struct handle *h); int (*id)(int v); int (*shut)(struct latch *l, int how); };
int call_id(const struct ops *o, int v) { return o->open ? -1 : o->id(v); }

/* a member placed past its type's alignment, a compound literal in a static's initializer, a va_list through the unit's own
   function */
struct buf { char on; char data[7] __attribute__((__aligned__(8))); };
int buf_at(struct buf *b, int i) { return b->data[i] * 100 + (int)sizeof *b + (int)__builtin_offsetof(struct buf, data); }

typedef struct { struct { int v; } raw; } lock_t;
struct head { lock_t lock; void *first; };
struct head list = { .lock = (lock_t) { { .v = 6 } }, .first = (void *)0 };

typedef __builtin_va_list va_list;
int vsnprintf(char *, unsigned long, const char *, va_list);
static int vput(char *to, const char *fmt, va_list ap) { return vsnprintf(to, 32, fmt, ap); }
int put(char *to, const char *fmt, ...) {
  va_list ap;
  int n;
  __builtin_va_start(ap, fmt);
  n = vput(to, fmt, ap);
  __builtin_va_end(ap);
  return n;
}
static struct line put_line = { "put, of any number", (void *)(unsigned long)&put };
static struct line * __attribute__((__used__)) __attribute__((__section__("listing"))) last_line = &put_line;

struct say { const char *fmt; va_list args; };
int say_to(char *to, struct say *s) { return vsnprintf(to, 32, s->fmt, s->args); }

struct tables { int (*cols)[]; };
int col(struct tables *t, int i) { return (*t->cols)[i]; }

#define SET_AT_START 1
unsigned long mask = SET_AT_START ? (1 << 5) : 0;
